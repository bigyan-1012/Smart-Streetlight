# Micro-Grid Smart Streetlight & Air Quality Monitoring Node

**Team:** APEX INNOVATORS  
**Project:** Micro-Grid Smart Streetlight & Air Quality Monitoring Node  
**Platform:** ESP32 + Blynk Cloud + Web Telemetry Dashboard

## 1. Project Overview

This project combines **adaptive street lighting** with **real-time environmental monitoring** in a single ESP32-based smart pole/node.
🌐 Live Product Website

🚀 Product Website:
https://streetlight-8.vercel.app/

The complete product demonstration, system architecture, team profile, and live telemetry interface are available on our official project website.

👉 Visit the Live Product Website

Website Features
🏙️ Project Overview — Problem statement, proposed smart-pole solution, and system architecture.
⚡ Adaptive Lighting Demonstration — Daytime OFF, 30% night standby, and 100% brightness during motion detection.
🌫️ Environmental Monitoring — MQ-135 air-quality and DHT11 temperature/humidity telemetry.
📡 Live Telemetry Hub — Real-time ESP32 sensor data synchronized through Blynk Cloud.
📊 Energy Analytics — Full-strength and standby lighting duration statistics.
👥 Team Profile — APEX INNOVATORS members, roles, and contributions.
🔧 Hardware Diagnostics — Sensor hardware, GPIO mapping, libraries, and firmware routines.

Live Demo: streetlight-8.vercel.app

The system addresses three main limitations of conventional streetlights:

- Continuous full-brightness operation can waste electricity.
- Environmental monitoring stations are expensive and sparsely deployed.
- Traditional lighting systems do not react locally to pedestrians/vehicles or changing daylight.

The proposed node uses an **LDR, PIR, DHT11, and MQ-135** with an ESP32. Sensor readings are processed at the edge, the streetlight brightness is controlled using PWM, and telemetry is synchronized with **Blynk Cloud** for live monitoring.

## 2. Key Features

- 🌙 **Adaptive streetlight control**
  - Daytime: **0% PWM / light OFF**
  - Night standby: **30% brightness**
  - Motion detected: **100% brightness**
  - Active motion hold: **20 seconds**

- 🌫️ **Air-quality monitoring**
  - MQ-135 gas/pollution sensing
  - Dashboard warning when the configured AQI threshold is exceeded
  - Audible emergency-siren behavior is supported in the dashboard/firmware design

- 🌡️ **Environmental telemetry**
  - DHT11 temperature
  - DHT11 relative humidity
  - Regular sensor polling without blocking the main system

- ☁️ **Cloud connectivity**
  - ESP32 telemetry is synchronized with Blynk Cloud
  - Dashboard displays live values and connection status

- 📊 **Web monitoring**
  - Live telemetry cards
  - Sensor inspection modals
  - AQI emergency banner
  - Persistent lighting-duration/session statistics
  - Team/project overview pages

## 3. System Architecture

```text
                  ┌──────────────────────┐
                  │       ESP32          │
                  │  Edge Controller     │
                  └──────────┬───────────┘
                             │
          ┌──────────────────┼──────────────────┐
          │                  │                  │
       Sensors            Control           Network
          │                  │                  │
   ┌──────┼───────┐     ┌────┴─────┐      Wi-Fi
   │      │       │     │ PWM LED  │        │
  DHT11  LDR    PIR     │  Driver │        ▼
   │      │       │     └──────────┘   Blynk Cloud
   │      │       │                         │
   └──────┴───────┘                         ▼
             │                         Web Dashboard
             ▼
      MQ-135 Air Quality
```

The project website describes the system dataflow as sensor acquisition, LED PWM dimming, and Blynk Cloud telemetry.

## 4. Hardware

| Component | Purpose | Project Configuration |
|---|---|---|
| ESP32 | Main controller + Wi-Fi | Central edge node |
| DHT11 | Temperature + humidity | GPIO 4 |
| MQ-135 | Air-quality/pollution sensing | GPIO 35 / ADC1_CH7 |
| HC-SR501 PIR | Motion detection | GPIO 27 |
| LDR | Day/night detection | GPIO 34 / ADC1_CH6 |
| Logic-level N-MOSFET + LED | Streetlight actuator | GPIO 18 / hardware PWM |
| Blynk Cloud | Remote telemetry | Virtual pins V0–V5 |

The web interface documents the virtual-pin mapping as **V0 temperature, V1 humidity, V2 air quality, V3 lighting, V4 motion, and V5 day/night mode**.

## 5. Lighting Control Logic

The core behavior is:

```text
                  Read ambient light
                         │
              ┌──────────┴──────────┐
              │                     │
            Day                   Night
              │                     │
          PWM = 0%             PWM = 30%
                                    │
                              Check PIR motion
                                    │
                         ┌──────────┴──────────┐
                         │                     │
                       No motion             Motion
                         │                     │
                     Stay 30%              PWM = 100%
                                               │
                                         Hold for 20s
```

The LDR threshold documented by the dashboard is **2000 ADC counts**. The PIR trigger resets the software motion timer and maintains full illumination for the configured 20-second period.

## 6. Environmental Monitoring

### DHT11

The DHT11 provides:

- Temperature
- Relative humidity

The web dashboard documents a **3-second polling interval** for these values.

### MQ-135

The MQ-135 is used to monitor gas/pollution levels.

The dashboard documents:

- GPIO 35 / ADC1_CH7
- Sampling approximately every **500 ms**
- AQI/emergency behavior when the reading exceeds **900** in the displayed project logic

> **Important:** The MQ-135 is presented by this project as an air-quality indicator. Its raw ADC value should not automatically be treated as a scientifically calibrated AQI measurement without sensor calibration and an appropriate conversion model.

## 7. Web Application

The uploaded web project contains three major HTML views/files:

### `index.html`

Project overview and presentation interface.

Includes:

- Project introduction
- Problem statement
- Proposed smart-pole architecture
- System architecture/dataflow section
- Hardware/circuit documentation
- Lighting-control explanation
- Environmental telemetry explanation
- Live telemetry entry point
- Team profile entry point

The page title identifies the project as **“Micro-Grid Smart Streetlight & Air Quality Monitoring Node | APEX INNOVATORS.”**

### `dashboard.html`

Dedicated **Live Telemetry | ESP32 Dashboard**.

It provides:

- ESP32 online/offline status
- Temperature card
- Humidity card
- AQI card
- Streetlight brightness/mode
- PIR motion status
- Day/night mode
- Clickable sensor diagnostics
- AQI emergency warning
- Audible alert control
- Sensor hardware/pin/library/routine information

### `team.html`

APEX INNOVATORS team/project portal.

The source identifies these roles:

- **Hrit Talukdar** — Team Leader; IoT Head & Architecture
- **Bigyan Jyoti Rout** — Technical Lead; Website & ESP32 Firmware Coder
- **Sanjeev Kumar Mahapatro** — Communication Lead
- **Shayan Saha** — Presentation Lead

## 8. Software Stack

### Embedded

- ESP32
- C/C++ Arduino-style firmware
- DHT sensor library
- ESP32 ADC/GPIO APIs
- ESP32 LEDC hardware PWM
- Wi-Fi connectivity
- Blynk telemetry/cloud communication

### Frontend

- HTML5
- CSS3
- JavaScript
- Plus Jakarta Sans
- Phosphor Icons
- Blynk/REST telemetry integration
- Responsive CSS grid
- Modal-based sensor diagnostics
- CSS animations and visual effects

## 9. Dashboard Telemetry Mapping

| Virtual Pin | Data |
|---|---|
| V0 | Temperature |
| V1 | Relative Humidity |
| V2 | Air Quality |
| V3 | Streetlight / LED brightness |
| V4 | Motion |
| V5 | Day/Night Mode |

The dashboard refresh logic is designed for near-real-time monitoring and displays an offline state if the ESP32/cloud data cannot be retrieved.

## 10. AQI Alert Logic

The displayed dashboard logic uses a configured threshold:

```text
if AQI > 900:
    show high-pollution warning
    activate emergency visual state
    trigger audible siren
else:
    show normal/clean status
```

The alert interface also provides an audio toggle.

## 11. Lighting Analytics

The project records lighting activity using persistent browser-side statistics, including:

- Full-strength activation sessions
- Total full-brightness duration
- Total standby duration
- Reset option for stored statistics

This helps demonstrate the project's energy-saving concept by comparing full-power activation with low-power standby operation.

## 12. Project Structure

Recommended repository layout:

```text
project/
├── index.html
├── dashboard.html
├── team.html
├── Devkit_copy_learnathon5.0.ino
├── system-architecture.jpg
├── circuit-breadboard.jpg
├── Hrit.jpg
├── Bigyan.jpg
├── sanjeev.jpg
├── shayan.jpg
└── README.md
```

Additional image/assets referenced by the HTML files should be kept in the same relative locations expected by the source.

## 13. Running the Web Interface

Because the frontend consists primarily of HTML/CSS/JavaScript:

1. Place the HTML files and referenced assets in the same project directory.
2. Open `index.html` in a browser for a basic local preview.
3. For a more reliable development environment, serve the directory using a local HTTP server.
4. Configure the Blynk/cloud endpoint and credentials expected by the firmware/dashboard before expecting live telemetry.
5. Verify that the ESP32 is connected to Wi-Fi and publishing the expected virtual-pin values.

## 14. ESP32 Setup

1. Open `Devkit_copy_learnathon5.0.ino` in Arduino IDE or an ESP32-compatible development environment.
2. Install the libraries required by the firmware.
3. Select the correct ESP32 board.
4. Configure Wi-Fi/Blynk credentials.
5. Connect the sensors according to the documented GPIO mapping.
6. Upload the firmware.
7. Open Serial Monitor and verify startup/network behavior.
8. Open the web dashboard and confirm that V0–V5 telemetry is updating.

**Security:** Do not commit real Wi-Fi passwords, Blynk authentication tokens, API keys, or other secrets to a public repository. Use placeholders or a separate local configuration mechanism.

## 15. Design Highlights

The frontend uses a modern dark/glassmorphism visual language with:

- Dark background
- Cyan, yellow, green, purple, orange, and rose accent colors
- Responsive card grids
- Sticky navigation
- Animated ambient glows
- Hover/3D card interactions
- Radial timer visualizations
- Modal diagnostics
- Online/offline status indicators
- Responsive layouts for different screen sizes

The project pages also use external **Google Fonts** and **Phosphor Icons**.

## 16. Strengths

- Integrates **lighting automation and environmental sensing** in one node.
- Uses edge-based motion/day-night decisions rather than relying entirely on the cloud.
- Reduces unnecessary full-brightness operation by using 30% night standby.
- Provides immediate full brightness when motion is detected.
- Combines hardware monitoring with a polished demonstration dashboard.
- Provides clear sensor diagnostics and project/team presentation.
- Uses ADC1 GPIOs for the analog sensors documented by the project, avoiding the ESP32 ADC2/Wi-Fi conflict described in the dashboard documentation.

## 17. Limitations / Points to Improve

These are engineering considerations for a production-ready version:

- MQ-135 readings require proper calibration before claiming accurate AQI values.
- DHT11 has relatively limited accuracy/range compared with more modern environmental sensors.
- A production deployment should include secure credential management.
- Blynk/cloud dependency should have a clearly defined offline fallback.
- Streetlight hardware should include appropriate power electronics, electrical protection, enclosure, and thermal management.
- Energy savings should be measured experimentally rather than assumed from the PWM percentages.
- A real deployment would benefit from historical data storage, device provisioning, OTA firmware updates, and fault monitoring.
- Outdoor sensing requires weatherproofing and sensor placement/calibration procedures.

## 18. Future Scope

Possible extensions include:

- Multi-node municipal deployment
- Centralized map of smart poles
- Historical AQI and environmental trend charts
- Solar/battery-powered nodes
- LoRaWAN or other long-range networking
- Predictive maintenance
- AI-based traffic/pedestrian prediction
- Adaptive brightness based on traffic density
- Calibrated particulate/gas sensing
- OTA firmware updates
- Role-based cloud access
- Automated reports for municipal operators

## 19. Team

### APEX INNOVATORS

| Member | Role | Main Contribution |
|---|---|---|
| Hrit Talukdar | Team Leader | IoT architecture, embedded systems, hardware calibration, coordination |
| Bigyan Jyoti Rout | Technical Lead | ESP32 C++ firmware, PWM/control logic, telemetry, frontend dashboard |
| Sanjeev Kumar Mahapatro | Communication Lead | Documentation, research, deployment strategy, project reporting |
| Shayan Saha | Presentation Lead | Presentation materials, system diagrams, visual deck, live demonstration |

## 20. Project Summary

**APEX INNOVATORS' Micro-Grid Smart Streetlight & Air Quality Monitoring Node** is an ESP32-based smart-infrastructure prototype that combines **adaptive street lighting, motion detection, ambient-light sensing, temperature/humidity monitoring, air-quality sensing, and cloud-connected telemetry**.

Its central idea is simple:

> **Keep streets safely illuminated when needed, reduce unnecessary lighting when they are empty, and use the same infrastructure to collect environmental information.**

---

### Source Files Analyzed

This README was prepared from the uploaded project files:

- `index.html`
- `dashboard.html`
- `team.html`
- `Devkit_copy_learnathon5.0.ino`

The HTML source explicitly identifies the project and its ESP32/Blynk telemetry architecture, while the dashboard documents the sensor mappings, thresholds, routines, and live monitoring behavior.
