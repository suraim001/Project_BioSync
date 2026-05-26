# BioSync

**BioSync** is an AI-powered, multi-device health monitoring ecosystem that seamlessly bridges wearable sensor hardware with cloud-based predictive analytics. 

The system leverages a coordinated dual-hardware framework to capture, sync, display, and analyze real-time physiological data to continuously evaluate user wellness.

## 🔄 System Architecture

1. **Ring Module**: A ultra-compact wearable that gathers continuous physiological metrics via integrated biosensors.
2. **Wrist Module**: A standalone smartwatch hub that pairs with the ring, displays live health readouts, and relays metrics to the cloud.
3. **Cloud Backend**: A secure ingestion pipeline that routes streaming metrics into an automated AI evaluation engine.
4. **AI Agent**: A machine learning model that analyzes historical and live data streams to instantly determine if the user is in distress or stable.

## 🚀 Core Features

* **Dual-Node Sync**: Ultra-low latency Bluetooth LE pairing between the ring and wrist hardware.
* **On-Wrist Analytics**: Live telemetry visualization directly on the smartwatch interface.
* **Intelligent Telemetry**: Streamlined data pipelines routing to cloud endpoints.
* **AI Wellness Diagnostics**: Real-time evaluation of user stability via predictive anomaly detection.

## 🛠️ Repository Structure

```text
biosync/
├── hardware/
│   ├── ring-module/      # Firmware for sensor ingestion and BLE transmission
│   └── wrist-module/     # Smartwatch application, UI display, and cloud uplink
├── backend/              # Cloud data ingestion and API services
└── ai-agent/             # Machine learning pipelines and inference models
```
## 📦 Getting Started

### Prerequisites
* **Hardware Compiler**: PlatformIO, Arduino IDE, or ESP-IDF (depending on your microcontrollers).
* **Backend Runtime**: Node.js v18+ or Python 3.10+.
* **AI Framework**: PyTorch or TensorFlow.

### Hardware Setup
1. Flash the firmware located in `hardware/ring-module/` to your ring controller.
2. Flash the firmware located in `hardware/wrist-module/` to your watch controller.
3. Turn on both devices to initiate automatic BLE pairing.

### Cloud & AI Deployment
```bash
# Clone the repository
git clone https://github.com/suraim001/Project_BioSync.git
cd BioSync

# Spin up the backend infrastructure and AI Agent
docker-compose up --build
```
