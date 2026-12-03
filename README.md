# Smart Aquarium Monitoring and Automatic Feeding System

![Platform](https://img.shields.io/badge/Platform-Arduino_Uno_(ATmega328P)-00979D?style=flat-square&logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Firmware-Embedded_C-00599C?style=flat-square&logo=c&logoColor=white)
![BOM](https://img.shields.io/badge/Hardware_Cost-~%E2%82%B9450--%E2%82%B9500-2EA44F?style=flat-square)
![Domain](https://img.shields.io/badge/Impact-Smart_Aquaculture_Automation-blueviolet?style=flat-square)

> **TL;DR for Recruiters:** A real-world, ultra-low-cost (**~₹450–₹500**) embedded automation system built in **Embedded C** on **Arduino Uno** that solves everyday aquarium care failures—preventing fish stress, overfeeding, and missed feeding cycles through non-blocking `millis()` scheduling, continuous DHT11 thermal monitoring, servo-actuated dispensing, live SSD1306 OLED telemetry, and fail-safe empty-hopper cutoffs without requiring internet or cloud infrastructure.

<p align="center">
  <img src="docs/hardware_architecture_3d.jpg" alt="3D Hardware Architecture Concept - Smart Aquarium Monitoring and Automatic Feeding System" width="760"/>
  <br/>
  <sub><em>Illustrative 3D Hardware Architecture Concept: Arduino Uno, DHT11 Sensor, SG90 Servo Dispenser Hopper &amp; SSD1306 I2C OLED Telemetry</em></sub>
</p>

---

## Real-World Problem & Why This System Is a Boon

Manual aquarium care frequently fails in busy households, hostels, labs, and small aquaculture setups:
- **Irregular or Missed Feedings:** Busy schedules and travel lead to underfeeding, stress, or fish mortality.
- **Overfeeding & Water Toxicity:** Manual estimation often dumps excess feed that decomposes, spiking ammonia and fouling tank water.
- **Blind Thermal Drift & Unnoticed Empty Hoppers:** Conventional cheap timers dispense blindly—even when the hopper is empty—and provide zero temperature visibility.
- **High Barrier of Existing Smart Systems:** Commercial IoT or computer-vision feeders cost significantly more and depend on continuous Wi-Fi/cloud connectivity.

**Our Solution:** A self-contained, plug-and-play embedded unit that runs reliably offline on a 5V supply, integrates sensing + actuation + real-time local alerts in a **~₹450–₹500 BOM**, and automatically halts actuation when food runs out.

---

## Project Ownership & Engineering Contributions

- **Bala Murugan T (`23BML0099`) — Project Lead, System Ideology & Hardware–Software Integrator**
  - Proposed the core system ideology: unifying thermal monitoring, timed portion dispensing, live OLED status, and fail-safe empty-hopper cutoffs into a single low-cost offline embedded architecture.
  - Designed and executed **end-to-end hardware–software integration** across the Arduino Uno (ATmega328P), DHT11 sensor, SG90 micro-servo, and SSD1306 I2C OLED display.
  - Engineered the **non-blocking `millis()` dual-timer control loop** (`2 s` sensing cadence + automated feeding scheduler) and fail-safe alert state machine (`WARNING: LOW FOOD` / `NO FOOD! REFILL!`).
  - Conducted hardware-in-the-loop prototype verification via Serial Monitor & OLED output and authored the technical report.
- **Team Member:** Gautham (`23BEC0156`)
- **Course & Faculty Advisor:** Embedded C Programming — Prof. Srinivasa Rao Inabathini, Vellore Institute of Technology (VIT)

---

## System Architecture & Control Flow

```mermaid
flowchart TD
    A["Power On & Init (setup)<br/>Serial · DHT11 · Servo (Pin 9, 0°) · OLED (I2C 0x3C)"] --> B{"OLED Init OK?"}
    B -- No --> C["Halt Safely (Infinite Loop)"]
    B -- Yes --> D["Non-Blocking Loop (millis)"]
    D --> E["Every 2,000 ms:<br/>Read DHT11 Temp"]
    D --> F["Every 20,000 ms (Test Cadence):<br/>Check foodQuantity > 0"]
    F -- Yes --> G["Servo 90° → Wait 800 ms → 0°<br/>foodQuantity--"]
    F -- No --> H["Stop Servo Actuation"]
    E --> I["Update OLED (0x3C) & Serial:<br/>Temp · HH:MM:SS · Food Left"]
    G --> I
    H --> I
    I --> J{"Alert Check"}
    J -- "foodQuantity == 0" --> K["Display: NO FOOD! REFILL!"]
    J -- "foodQuantity <= 2" --> L["Display: WARNING: LOW FOOD"]
```

---

## Hardware Architecture & Cost Breakdown

| Component | Interface / Pin | Role in System | Approx. Cost |
| :--- | :--- | :--- | :---: |
| **Arduino Uno (ATmega328P clone)** | Main MCU | Runs Embedded C scheduler, state logic & telemetry | ₹250 |
| **DHT11 Temperature Sensor** | Digital GPIO | Reads ambient/water-adjacent temperature every `2 s` | ₹80 |
| **SG90 Micro Servo Motor** | Digital `Pin 9` | Opens hopper (`90°` for `800 ms`) and closes (`0°`) | ₹120 |
| **OLED Display (SSD1306)** | I2C (`0x3C`) | Shows `Temp`, `Time (HH:MM:SS)`, `Food Left`, and alerts | ₹50 *(reused/optional)* |
| **Jumper Wires & Miscellaneous** | 5V Power / Bus | Interconnects and power distribution | ₹50 |
| **Total Hardware BOM** | — | **Complete standalone unit** | **~₹450 – ₹500** |

---

## Key Firmware Features & Verified Prototype Behavior

1. **Non-Blocking Multi-Task Scheduling:** Uses `millis()` delta checks (`currentMillis - previousTempTime >= 2000` and `currentMillis - previousFeedTime >= 20000`) instead of blocking long delays, keeping temperature sampling and OLED uptime (`HH:MM:SS`) responsive continuously.
2. **Deterministic Portion Tracking & Safety Cutoffs:**
   - Starts with `foodQuantity = 10` and decrements after each completed `90° → 800 ms → 0°` dispense cycle.
   - Triggers **`WARNING: LOW FOOD`** when `foodQuantity <= 2`.
   - Locks out servo actuation and displays **`NO FOOD! REFILL!`** when `foodQuantity == 0`.
3. **OLED Failure Guard:** Checks SSD1306 initialization on I2C address `0x3C` during `setup()` and halts execution safely if hardware communication fails.

### Sample Verified Serial Monitor Output (from Prototype Testing)
```text
Aquarium Monitoring System Started
Temp: 25.20 C | Food: 10
Temp: 25.20 C | Food: 10
Temp: 25.30 C | Food: 10
Temp: 25.20 C | Food: 10
Feeding done. Food left: 9
Temp: 25.20 C | Food: 9
Temp: 25.10 C | Food: 9
```

---

## Repository Structure

```text
smart-aquarium-feeder/
├── README.md                              # Project overview, real-world impact, architecture & BOM
├── LICENSE                                # MIT License
├── .gitignore                             # Arduino / Embedded C build & IDE exclusions
├── src/
│   └── smart_aquarium_feeder.ino          # Complete Arduino Embedded C firmware
└── docs/
    ├── hardware_architecture_3d.jpg       # Clean 3D hardware & OLED concept render
    └── technical_architecture_and_bom.md  # Design rationale, literature insights, limitations & roadmap
```

---

## How to Build & Run

1. Open [src/smart_aquarium_feeder.ino](src/smart_aquarium_feeder.ino) in the **Arduino IDE**.
2. Install the required libraries via **Library Manager**:
   - `DHT sensor library` (by Adafruit)
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
   - Built-in `Wire` and `Servo` libraries
3. Wire the hardware:
   - **SG90 Servo Signal** → `Pin 9`
   - **SSD1306 OLED (I2C)** → `SDA` (`A4`), `SCL` (`A5`), address `0x3C`
   - **DHT11 Data** → `Pin 2` *(or update `#define DHTPIN` to match your board wiring)*
4. Select **Board: Arduino Uno**, choose your COM port, and click **Upload**.
5. Open **Serial Monitor** at `9600 baud` to observe live temperature and feeding logs alongside the OLED readout.

---

## Known Limitations & Production Roadmap

As documented in [docs/technical_architecture_and_bom.md](docs/technical_architecture_and_bom.md):
- **Waterproof Sensing:** Replace the non-waterproof DHT11 with a submerged DS18B20 probe plus pH, turbidity, and water-level sensors.
- **True Wall-Clock Scheduling:** Add an I2C **RTC (DS3231)** module for exact time-of-day feeding schedules across power cycles.
- **Physical Hopper Level Sensing:** Add an IR or ultrasonic sensor to detect physical feed depletion instead of relying solely on software portion counting.
- **IoT & Multi-Tank Scaling:** Extend with ESP32/Wi-Fi telemetry for mobile refill notifications and automated filtration control.

---

## License

This project is released under the [MIT License](LICENSE).

