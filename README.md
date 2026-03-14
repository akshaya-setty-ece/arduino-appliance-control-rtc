# Arduino RTC Based Appliance Control System

## 📌 Project Overview
This project implements a **calendar-based appliance scheduling system using Arduino UNO and an RTC (Real Time Clock) module**. The system automatically turns an appliance **ON and OFF at scheduled date and time** using a relay module.

The current date, time, and appliance status are displayed on a **16x2 LCD display**, allowing the user to monitor the system easily.

This project demonstrates **real-time automation using embedded systems** and can be applied in smart home and automation systems.

---

## ⚙️ Components Used
- Arduino UNO
- DS3232 RTC Module
- 16x2 LCD Display
- Relay Module
- Servo Motor
- LED
- Breadboard
- Resistors
- Jumper Wires
- Power Supply

---

## 🛠️ Working Principle
1. The **RTC module keeps track of real-time date and time**.
2. Arduino continuously reads the time from the RTC module.
3. When the current time matches the **scheduled ON time**, the relay is activated.
4. When the **scheduled OFF time** is reached, the relay turns OFF.
5. The LCD displays:
   - Current Date
   - Current Time
   - Appliance Status (ON/OFF)

---

## 🔌 Circuit Diagram (Simulation)

The following diagram shows the simulation connections between Arduino, RTC module, LCD display, and relay.

![Simulation Connections](simulation_connection.jpg.jpeg)

---

## 🔧 Hardware Connections

The circuit connections used to interface the Arduino, RTC module, LCD, and relay are shown below.

![Hardware Connections](hardware--_connections.jpg.jpeg)

---

## 🔧 Hardware Output

The physical hardware implementation of the project is shown below.

![Hardware Output](hardware_output.jpg.jpeg)

---

## 🖥️ Serial Monitor Output

The serial monitor displays the current time and device state for monitoring and debugging.

![Serial Monitor Output](arduino_serial_output.jpg.jpeg)

---

## 💻 Arduino Code

The Arduino program reads time from the RTC module and controls the relay based on the scheduled ON and OFF times.

File included in this repository:

`arduino ide code rtc.ino`

---

## 🚀 Features
- Real-time appliance scheduling
- Automatic ON/OFF control
- LCD display for date, time, and status
- Serial monitor debugging
- Expandable for multiple devices

---

## 📚 Applications
- Smart home automation
- Automatic lighting systems
- Industrial device scheduling
- Energy-saving automation systems

---

## 🔮 Future Improvements
- IoT-based remote monitoring
- Mobile application control
- Multiple device scheduling
- Integration with WiFi modules like ESP8266/ESP32

---

## 👨‍💻 Author
**Akshaya Setty Konappagari**  
B.Tech – Electronics and Communication Engineering (ECE)
