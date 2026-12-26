# Nearby Resident Toll Relief

A GPS-enabled FASTag concept and Wokwi simulation for fairer, location-aware toll pricing on short local trips near a toll plaza.

## Live Simulation
👉 **[Run Live Simulation on Wokwi](https://wokwi.com/projects/481508234524219393)**

## Overview
Residents living next to toll gates can face disproportionate recurring charges under flat tolling. This proposal pairs a verified home zone and location evidence with FASTag identification so authorities can evaluate eligible local segments, mixed journeys, and standard-rate crossings under published rules.

## What's in This Repository
* `sketch.ino` — Main microcontroller source code for the simulation.
* `diagram.json` — Wokwi circuit layout and wiring connections.
* `libraries.txt` — Required Arduino/Wokwi libraries.
* `wokwi-project.txt` — Wokwi project reference file.
* `Nearby_Resident_Toll_Relief_p3.pdf` — 10-slide concept proposal covering workflow, architecture, safeguards, distance bands, app flow, and pilot KPIs *(upload this file to the repo if not added yet)*.

## Key Pillars
* **Architecture:** In-vehicle GPS/GNSS + FASTag pairing, trip/zone validation service, and toll-operator tariff/audit integration.
* **Safeguards:** Minimal data retention, map matching and GPS-gap handling, transparent eligibility rules, and receipts/appeals.
* **Pilot Plan:** Single-plaza trial measuring resident savings, band accuracy, device reliability, and dispute resolution time.
