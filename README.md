<div align="center">

  <h1 style="color: #00f0ff;">🔥 IGNITION BURN VERIFIER & TIMER</h1>
  <p style="color: #ffb700; font-family: monospace;">> ROCKET ENGINE IGNITION // DUAL-PIN TELEMETRY & BURN-DURATION PROTOCOL</p>

  <p>
    <img src="https://img.shields.io/badge/SYSTEM-ONLINE-108de0?style=for-the-badge&logo=icloud&logoColor=black" alt="Status" />
    <img src="https://img.shields.io/badge/CORE-ARDUINO_UNO-f7366d?style=for-the-badge&logo=arduino&logoColor=black" alt="Core" />
    <img src="https://img.shields.io/badge/SENSOR-KY_026_IR_FLAME-success?style=for-the-badge&logo=sensor&logoColor=white" alt="Sensor" />
  </p>

  <br>

  <a href="YOUR_TINKERCAD_SHARE_LINK_HERE">
    <img src="https://img.shields.io/badge/LAUNCH-TINKERCAD_SIMULATION-f28313?style=for-the-badge&logo=autodesk&logoColor=black" alt="Tinkercad Simulation" />
  </a>

</div>

---

### 📡 System Overview
An Arduino-powered propulsion test-stand verifier engineered to detect rocket engine ignition, track peak infrared flame intensity, and measure total burn duration in milliseconds. Built with **dual-pin verification** combining continuous analog telemetry (`A0`) with the KY-026 module's hardware comparator output (`D0`) to confirm ignition and prevent false triggers.

> **Note for Visitors:** Click the orange **"LAUNCH TINKERCAD SIMULATION"** badge above to test the interactive circuit live in your browser.

---

### ⚙️ Hardware Components & Pin Mapping
* **Microcontroller:** Arduino Uno (C++ Firmware)
* **Flame Sensor:** KY-026 Infrared Flame Sensor Module
  * `A0` (Analog Output) → Arduino **`A0`** *(Inverted output: lower value = stronger flame, ~1010 idle / ~25 flame)*
  * `D0` (Digital Output) → Arduino **Pin `2`** *(Hardware comparator trip via onboard potentiometer; `LOW` on flame)*
* **Display:** 16×2 I2C LCD Cockpit Display (`0x27`)
* **Visual & Audio Alerts:** Status LED (Pin **`13`** / `LED_BUILTIN`) & Piezo Buzzer (Pin **`5`**)

---

### 💻 System Sequence & State Machine

```mermaid
graph TD
    S1["[ STATE 01: STANDBY ]<br/>A0 > 650 | D0 = HIGH"] -->|"A0 <= 650 AND D0 == LOW"| S2["[ STATE 02: IGNITION ]<br/>Burnstart_ms = millis() | LED ON | Buzzer ON"]
    S2 -->|"Active Burn (A0 <= 650)"| Track["Track Peak Flame<br/>if (reading < peakreading)"]
    Track --> S2
    S2 -->|"Flame Lost (A0 > 650)"| S3["[ STATE 03: COMPLETE ]<br/>Burnduration_ms = now - Burnstart_ms<br/>Display BurnTime & PeakRead"]
    S3 -->|"Reset / Next Run"| S1
```

<p> 🔬 Calibration Notes: <br>
Inverted Analog Signal (A0): Stronger infrared radiation pulls A0 lower (down toward 0). Standby sits near 1008–1013, with the software threshold set at 650. Peak intensity is tracked with reading < peakreading.            
<br>
Digital Comparator (D0): The onboard blue potentiometer sets the hardware trip point for D0. On this module, idle reads 1 (HIGH) and flame detection pulls it to 0 (LOW). /<p>

| Engineered, debugged, and deployed by Vihaan Parab.
