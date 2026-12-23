# 🔌 Hardware Integration Guide: LED Light & DC Motor Fan

This guide explains how to connect your **Physical LED Light** and **DC Motor Fan** to your Arduino and control them in real time using your webcam hand gestures and 3D web dashboard.

---

## 📦 Required Components
1. **Arduino Board** (Arduino Uno, Nano, Mega, Leonardo, or ESP32)
2. **1x LED** (Any color, e.g., 5mm Red/Yellow/Blue for Living Room Light)
3. **1x 220Ω or 330Ω Resistor** (Current limiter for LED)
4. **1x DC Motor** (3V-6V Toy DC Motor for Bedroom Fan)
5. **Motor Driver or Relay / Transistor**:
   - *Option A (Recommended)*: 5V Relay Module (Channel 2)
   - *Option B*: NPN Transistor (2N2222 / TIP120) with 1kΩ resistor & 1N4007 flyback diode
   - *Option C*: L298N / L293D Motor Driver Module
6. **Breadboard & Jumper Wires**
7. **USB Cable** (Connecting Arduino to your Mac/PC)

---

## 📐 Circuit Wiring Diagram

```
                 ARDUINO UNO / NANO / MEGA
                 =========================
                             
  PIN 8 ----------------[ 220Ω Resistor ]---> (Anode +) [ LED ] (Cathode -) ---> GND
  
  PIN 9 ------------------------------------> IN / Signal (Relay or Transistor Base)
                                                    |
                                                    v
  5V / External Power --------------------> [ DC MOTOR (+) ]
  Motor Driver / Relay Out ---------------> [ DC MOTOR (-) ]
  
  GND   ------------------------------------> Relay GND / Transistor Emitter / Driver GND
```

### Pin Assignment Summary:
| Component | Arduino Pin | Description |
| :--- | :--- | :--- |
| **Living Room LED Light** | **Digital Pin 8** | Connect to positive leg (anode) of LED via 220Ω resistor. Negative leg to GND. |
| **Bedroom DC Motor Fan** | **Digital Pin 9** | Connect to IN pin of Relay Module or Base of NPN Transistor / Driver. |
| **Ground** | **GND** | Common ground shared between Arduino, LED, and Motor Driver. |

> [!CAUTION]
> **Do not connect the DC motor directly to an Arduino pin!**
> Microcontroller pins only supply ~20-40mA of current. DC motors draw 200mA-1000mA and generate inductive reverse-voltage spikes when stopping. Always use a Relay Module, Transistor (with flyback diode), or Motor Driver.

---

## ⚡ Step 1: Upload Arduino Code

1. Open the **Arduino IDE** on your computer.
2. Connect your Arduino board via USB.
3. In Arduino IDE:
   - Go to **Tools > Board** and select your board (e.g. *Arduino Uno* or *Arduino Nano*).
   - Go to **Tools > Port** and select your connected USB port (e.g. `/dev/cu.usbmodem...` on Mac or `COM3` on Windows).
4. Open the file:
   `hardware-optional/arduino_smart_home.ino`
5. Click **Upload** (the Right Arrow icon `➔`).
6. Once uploaded, open **Tools > Serial Monitor** set to `9600 Baud` to verify:
   ```
   STATUS:ARDUINO_READY
   INFO:Pins Configured - LED:Pin8, MOTOR:Pin9
   ```
   *(Note: Close Serial Monitor before connecting through Dashboard or Bridge so the port is free)*.

---

## 🚀 Step 2: Connect Arduino to Your System

You have **two easy ways** to connect your Arduino:

### Method 1: Direct 1-Click Connect from Dashboard (Web Serial)
1. Open your Dashboard in Google Chrome / Edge: `http://localhost:4200`
2. Navigate to **Smart Devices** or **Settings**.
3. Click the **🔌 Connect Arduino (USB Serial)** button.
4. Select your Arduino port from the browser popup and click **Connect**.
5. Done! Any hand gesture or manual button click will now instantly control the physical LED and DC Motor!

### Method 2: Python Serial Bridge (Background Daemon)
If you prefer running a command in terminal:
```bash
# 1. Install dependencies
pip3 install pyserial requests

# 2. Run the bridge
python3 hardware-optional/serial_bridge.py
```
The script will automatically detect your Arduino USB port, connect at 9600 baud, and synchronize all gesture events from `http://localhost:8080/api/devices`.

---

## ✋ Hand Gesture Control Test

| Gesture | Detected Action | Hardware Response |
| :--- | :--- | :--- |
| ✋ **OPEN_PALM** | `LIGHT_ON` | **LED on Pin 8 lights UP (ON)** |
| ✊ **CLOSED_FIST** | `LIGHT_OFF` | **LED on Pin 8 turns OFF** |
| 👍 **THUMBS_UP** | `FAN_ON` | **DC Motor on Pin 9 spins (ON)** |
| 👎 **THUMBS_DOWN** | `FAN_OFF` | **DC Motor on Pin 9 stops (OFF)** |
