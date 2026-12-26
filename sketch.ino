#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define BTN_ENROLL 14
#define BTN_TRIP   27
#define POT        34
#define LED_GREEN  26
#define LED_RED    25
#define BUZZER     33

// ---- Authority-set rules (illustrative only, as in your slide 8) ----
const float BASE_TOLL    = 100.0;   // standard toll in Rs
const float HOME_RADIUS  = 2.0;     // km
const float LOCAL_BAND   = 1.0;     // km  -> 50% off
const float MIXED_BAND   = 2.5;     // km  -> 25% off
const double HOME_LAT = 12.9700, HOME_LON = 80.1360;

// ---- Simulated GPS route: 12 waypoints, last one is the toll gate ----
const int N = 12;
double lat[N], lon[N];

bool enrolled = false;
const char* FASTAG_ID = "TN-FT-0001";

double haversine(double la1, double lo1, double la2, double lo2) {
  const double R = 6371.0;
  double dLa = (la2 - la1) * DEG_TO_RAD, dLo = (lo2 - lo1) * DEG_TO_RAD;
  double a = sin(dLa/2)*sin(dLa/2) +
             cos(la1*DEG_TO_RAD)*cos(la2*DEG_TO_RAD)*sin(dLo/2)*sin(dLo/2);
  return 2 * R * asin(sqrt(a));
}

void show(String l1, String l2) {
  lcd.clear(); lcd.setCursor(0,0); lcd.print(l1);
  lcd.setCursor(0,1); lcd.print(l2);
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_ENROLL, INPUT_PULLUP);
  pinMode(BTN_TRIP, INPUT_PULLUP);
  pinMode(LED_GREEN, OUTPUT); pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  lcd.init(); lcd.backlight();
  for (int i = 0; i < N; i++) { lat[i] = 12.9700; lon[i] = 80.1000 + i * 0.0045; }
  show("Toll Relief", "Not enrolled");
  Serial.println("System ready. Press ENROLL to verify home zone.");
}

void runTrip(int startIdx) {
  digitalWrite(LED_GREEN, LOW); digitalWrite(LED_RED, LOW);
  Serial.println("\n--- TRIP BEGINS --- FASTag: " + String(FASTAG_ID));

  // 1. Location check: is the trip start inside the home zone?
  double distHome = haversine(lat[startIdx], lon[startIdx], HOME_LAT, HOME_LON);
  bool inZone = distHome <= HOME_RADIUS;

  // 2. Drive along the route, measuring distance from GPS fixes
  double dist = 0;
  for (int i = startIdx; i < N; i++) {
    if (i > startIdx) dist += haversine(lat[i-1], lon[i-1], lat[i], lon[i]);
    Serial.printf("GPS fix: %.4f, %.4f  dist=%.2f km\n", lat[i], lon[i], dist);
    show("Approaching toll", String(dist, 2) + " km");
    delay(300);
  }

  // 3. Price the crossing
  float discount = 0; String band;
  if (!enrolled)            band = "Not enrolled";
  else if (!inZone)         band = "Outside home zone";
  else if (dist <= LOCAL_BAND) { band = "Local segment"; discount = 0.50; }
  else if (dist <= MIXED_BAND) { band = "Mixed journey"; discount = 0.25; }
  else                         band = "Beyond local band";

  float charge = BASE_TOLL * (1 - discount);
  Serial.println("--- RECEIPT ---");
  Serial.println("Band: " + band);
  Serial.printf("Trip distance: %.2f km\nStandard: Rs %.0f\nCharged: Rs %.0f\n",
                dist, BASE_TOLL, charge);

  // 4. Adjust and show result
  show(band, "Rs " + String(charge, 0));
  digitalWrite(discount > 0 ? LED_GREEN : LED_RED, HIGH);
  tone(BUZZER, 1000, 300);
}

void loop() {
  if (digitalRead(BTN_ENROLL) == LOW) {
    enrolled = true;
    show("Home zone", "verified");
    Serial.println("Resident enrolled: home zone verified.");
    delay(500);
  }
  if (digitalRead(BTN_TRIP) == LOW) {
    int startIdx = map(analogRead(POT), 0, 4095, 0, N - 2);  // trip start point
    runTrip(startIdx);
    delay(1000);
  }
}