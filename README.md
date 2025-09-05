# 🚆 Dynamic Load Coach Indicator

A microcontroller-based project to monitor and display real-time passenger load in a train coach using **Arduino UNO, IR sensors, LEDs, LCD, and buzzer**.  
The system detects passenger entry/exit, updates seat availability, and provides alerts when the coach is near full or full.

---

## 📌 Features
- **Automatic Passenger Counting** using IR sensors at coach entry/exit.
- **Real-time Display** of passenger count and available seats on LCD (I2C).
- **LED Indicators**:
  - 🟢 Green → Coach Empty
  - 🟡 Yellow → Near Full
  - 🔴 Red → Full
- **Buzzer Alerts**:
  - Short beep on entry/exit
  - Triple beep when coach is full
- **Low-cost & Scalable** solution for smart railway systems.

---

## 🛠️ Components Used
- Arduino UNO
- IR Sensors (Entry & Exit detection)
- 16x2 LCD with I2C Module
- LEDs (Red, Yellow, Green)
- Buzzer
- Resistors (220 Ω)
- Power Supply (5V)
- Connecting wires & model coach

---

## ⚡ Circuit Diagram
*(Insert your schematic/breadboard diagram image here)*  
Example:  
![Circuit Diagram](circuit_diagram.png)

---

## 📂 Project Structure
