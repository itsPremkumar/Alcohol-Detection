# Alcohol Detection Smart Helmet System

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

A safety system designed to prevent drunk driving using a Smart Helmet and a Motor Lock. This project uses two NodeMCU (ESP8266) boards communicating via ESP-NOW to detect if a helmet is worn and if the rider has consumed alcohol.

## 🚀 Features
- **Helmet Detection**: Uses an IR sensor to verify if the helmet is being worn.
- **Alcohol Detection**: Uses an MQ-3 sensor to monitor alcohol levels in the rider's breath.
- **Wireless Lock**: Uses ESP-NOW (no WiFi needed) to communicate between the helmet and the vehicle.
- **Relay Control**: Automatically disables the vehicle's ignition/motor if conditions are not met.
- **OLED Display**: Real-time status monitoring on the receiver side.

## 📁 Project Structure
- `firmware/sender`: Code for the NodeMCU mounted on the helmet (Sensors).
- `firmware/receiver`: Code for the NodeMCU mounted on the vehicle (Motor Control & Display).
- `docs/`: Future documentation, schematics, and images.

## 🛠️ Hardware Requirements
- 2x NodeMCU (ESP8266)
- 1x MQ-3 Alcohol Sensor
- 1x IR Proximity Sensor
- 1x SSD1306 OLED Display (128x64)
- 1x Relay Module (5V)
- Jumper wires and breadboard/PCB

## 🔧 Installation & Setup
1.  **Install PlatformIO**: We recommend using [PlatformIO IDE](https://platformio.org/platformio-ide) for VS Code.
2.  **Clone the Repository**:
    ```bash
    git clone https://github.com/yourusername/alcohol-detection.git
    ```
3.  **Flash the Sender**:
    - Open `firmware/sender` in PlatformIO.
    - Connect the "Helmet" NodeMCU.
    - Click **Upload**.
4.  **Flash the Receiver**:
    - Open `firmware/receiver` in PlatformIO.
    - Connect the "Vehicle" NodeMCU.
    - Click **Upload**.

## 🤝 Contributing
Contributions are welcome! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

## 📜 License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
