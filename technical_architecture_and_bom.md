# Technical Architecture, Literature Context & Roadmap

**Project:** Smart Aquarium Monitoring and Automatic Feeding System  
**Institution:** Vellore Institute of Technology (VIT) — *Embedded C Programming*  
**Faculty Advisor:** Prof. Srinivasa Rao Inabathini  
**Project Lead & Integrator:** Bala Murugan T (`23BML0099`)  
**Team Member:** Gautham (`23BEC0156`)

---

## 1. Engineering Design Rationale

### Why Non-Blocking `millis()` Matters
Naive Arduino feeders rely on multi-second or multi-hour `delay()` calls, which freeze sensor polling and UI updates. This system uses independent `millis()` interval comparisons:
- **Thermal Loop (`2000 ms`):** Keeps temperature visibility fresh without stalling display refreshes.
- **Feeding Loop (`20000 ms` test cadence):** Triggers mechanical actuation (`90° → 800 ms → 0°`) only when the feeding interval elapses and `foodQuantity > 0`, making the production transition to multi-hour intervals a single constant change.

### Why Offline Embedded Architecture
Reviewing prior smart-aquaculture designs highlights a common gap:
- **Fuzzy-logic / Computer-Vision feeders** improve precision but demand expensive compute and camera hardware.
- **IoT-only feeders** add mobile alerts but introduce continuous Wi-Fi dependency and higher BOM cost.
- **Basic Arduino timers** dispense food blindly without thermal monitoring or empty-hopper alerts.

This design bridges the gap by combining **monitoring + automated actuation + local OLED safety alerts** on an **ATmega328P** at a total hardware cost of **~₹450–₹500**.

---

## 2. Prototype Evaluation & Observed Constraints

### Verified Behavior
- **Startup Guard:** Halts safely in an infinite loop if SSD1306 I2C initialization (`0x3C`) fails.
- **Telemetry Accuracy:** Serial Monitor and OLED simultaneously report live DHT11 temperature (`~25.10–25.40 °C` during bench testing), formatted uptime (`HH:MM:SS`), and remaining portion count.
- **Alert Transitions:**
  - `foodQuantity <= 2` → Displays `"WARNING: LOW FOOD"`
  - `foodQuantity == 0` → Displays `"NO FOOD! REFILL!"` and disables servo actuation

### Identified Constraints & Next-Generation Upgrades
1. **Sensor Waterproofing:** DHT11 measures ambient/near-surface temperature; upgrading to a waterproof probe (e.g., DS18B20) plus pH, turbidity, and water-level sensors enables full water-quality monitoring.
2. **Schedule Persistence:** `millis()` resets on power loss; adding an RTC module provides wall-clock scheduling.
3. **Closed-Loop Hopper Sensing:** Replacing software decrement tracking (`foodQuantity--`) with physical optical/ultrasonic level sensing prevents false counts after manual refills.
4. **Multi-Tank & IoT Expansion:** Scaling to networked controllers with mobile notifications and camera-based fish behavior monitoring.

---

## 3. Literature References

1. R. Aisuwarya and E. F. Suhendra, "Development of Automatic Fish Feeding System Based on Gasping Behavior," *Proc. IEEE ICITSI*, 2018, pp. 470–473.
2. N. H. Harani, A. S. Sadiah, and A. Nurbasari, "Smart Fish Feeder Using Arduino Uno With Fuzzy Logic Controller," *Proc. IEEE ICCED*, 2019.
3. M. J. M. Autos et al., "Automated Aquaponics System and Water Quality Monitoring with SMS Notification," *Proc. IEEE TENCON*, 2020.
4. H. Kuroki et al., "Development of Simulator for Efficient Aquaculture Using Intelligent Techniques," *Proc. IEEE ICIPRoB*, 2020.
5. V. U. Tjhin and R. E. Riantini, "Intelligent Feeder Development Plan for Fish Feed Technology," *Proc. IEEE ICORIS*, 2021.
6. A. Abu-Khadrah et al., "IoT Based Smart Fish Feeder and Monitoring System," *Proc. IEEE ICBATS*, 2022.
7. W. C. Hu et al., "Computer Vision-Based Intelligent Fish Feeding System Using Deep Learning," *IEEE Sensors Journal*, vol. 22, no. 7, pp. 7185–7194, 2022.
8. S. Susilawati et al., "Design and Implementation of Automatic Fish Feeder Using Microcontroller," *Mechanical Engineering for Society and Industry*, 2023.
9. M. I. Nugraha and B. D. Cahyono, "Arduino-Based Automatic Fish Feeding Device Prototype," *Journal of Computer Science Advancements*, vol. 1, no. 5, 2024.
10. Z. C. Francisco et al., "Automatic Fish Feeder System Using Arduino Uno," *International Journal of Research Studies in Educational Technology*, vol. 8, no. 4, 2024.
11. S. R. Kumbhar and S. V. Patil, "Design of Low-Cost Automatic Fish Feeder Using Microcontroller," *IJERT*, 2018.
12. P. Singh and R. Kumar, "Smart Aquarium Monitoring System Using Embedded Systems," *International Journal of Computer Applications*, 2019.
13. A. Sharma et al., "Automatic Fish Feeding System Using Arduino and RTC," *IJITEE*, 2020.
14. M. Rahman et al., "IoT-Based Smart Aquarium with Real-Time Monitoring," *IEEE Access*, 2021.
15. J. Lee and K. Park, "Wireless Sensor Network for Aquaculture Monitoring," *Sensors*, vol. 21, no. 5, 2021.
16. D. Patel and H. Shah, "Embedded System Design for Automatic Fish Feeder," *International Journal of Embedded Systems*, 2022.
17. T. Nguyen et al., "Smart Feeding System for Aquaculture Using IoT," *Procedia Computer Science*, 2022.
18. R. Gupta et al., "Low-Cost Water Quality Monitoring System for Aquariums," *International Journal of Environmental Engineering*, 2023.
19. L. Chen et al., "AI-Based Fish Behavior Monitoring and Feeding System," *IEEE Trans. Ind. Electron.*, 2023.
20. K. Das and S. Roy, "Design of Automated Aquarium System with Sensors and Alerts," *International Journal of Smart Technology*, 2024.

