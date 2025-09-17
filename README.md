
# Automotive Parking Sensor System with CAN Bus Communication

## Project Overview

This project implements a smart automotive parking sensor system using Arduino microcontrollers, MCP2515 CAN Bus modules, and a 1.8" SPI TFT display. The system reads obstacle distance data from an ultrasonic sensor, transmits the data over a CAN network, and provides real-time visual and acoustic alerts through the TFT display and buzzer.

---
## Project Video
  [📹 Watch Working of Project here 📺](https://www.linkedin.com/posts/kartik-verma-2969a71ab_arduino-canbus-embedded-activity-7367909584339935232-GcA0?utm_source=share&utm_medium=member_desktop&rcm=ACoAADEXNtIBY58IUKipPE6HyE3g9RW9TH1jyWc)
  
## Features

- **Dual Microcontroller Setup:**  
  - Arduino Leonardo as the transmitter node with ultrasonic sensor integration.  
  - Arduino Uno R4 WiFi as the receiver node with CAN message decoding, TFT display updates, and buzzer control.

- **CAN Bus Communication:**  
  - Reliable and robust Controller Area Network (CAN) bus with MCP2515 modules for message exchange.

- **Real-Time Alerts:**  
  - Visual parking status on a color TFT display with messages such as "Safe", "Warning", and "Stop".  
  - Buzzer alerts with variable beep patterns based on obstacle distance.

- **Modular and Scalable:**  
  - Separate unique Chip Select (CS) lines for SPI devices (CAN module and TFT display) sharing the SPI bus.  
  - Easily extendable for additional sensor nodes or advanced CAN functionality.

---

## Hardware Components

- Arduino Leonardo (Ultrasonic sensor node)  
- Arduino Uno R4 WiFi (Display and alert node)  
- MCP2515 CAN Bus modules (x2)  
- HC-SR04 Ultrasonic distance sensor  
- 1.8" SPI TFT Display (ST7735)  
- Active buzzer  
- Breadboard and jumper wires for prototyping

---

## Wiring Summary

### Arduino Leonardo (Transmitter Node)
- Ultrasonic sensor connected to digital pins (Trig/Echo)  
- MCP2515 CAN module connected to SPI pins (ICSP header) with CS and INT pins on digital pins  
- Common GND and 5V power

### Arduino Uno R4 WiFi (Receiver Node)
- MCP2515 CAN module connected to SPI (D11-MOSI, D12-MISO, D13-SCK) with CS on D10 and INT on D2  
- 1.8" SPI TFT display connected sharing SPI bus with separate CS, DC, and RESET pins  
- Buzzer connected to a free digital output pin (e.g., D5)  
- Common GND and 5V power

---

## Software Description

- Ultrasonic sensor readings are captured by Arduino Leonardo and converted to distance values.  
- Distance data is packed into CAN messages and sent via MCP2515 module.  
- Arduino Uno R4 WiFi receives CAN messages via MCP2515, extracts distance info, and updates the TFT display with appropriate parking status.  
- Buzzer is activated with beeps related to proximity thresholds.

---

## Installation and Usage

1. Connect hardware modules as per the wiring summary.  
2. Load the transmitter Arduino Leonardo code to send ultrasonic distance over CAN.  
3. Load the receiver Arduino Uno code to receive CAN messages, display data, and control buzzer.  
4. Power the system via USB or stable 5V supply.  
5. Monitor Serial output for debugging if necessary.

---

## Skills Demonstrated

- Embedded C/C++ programming for Arduino  
- Sensor interfacing and signal processing (Ultrasonic sensor)  
- CAN bus communication and message formatting  
- SPI bus management with multiplexed devices (CAN module and TFT display)  
- Real-time data visualization using TFT display libraries  
- Actuator control with buzzer for feedback  
- Hardware wiring and circuit prototyping  
- Debugging and system reliability improvements

---

## References

- MCP2515 CAN Bus Module datasheet and Arduino libraries  
- Adafruit ST7735 TFT display examples  
- Ultrasonic sensor HC-SR04 operating principles

---

## Author

**Kartik Verma**  
[GitHub Portfolio](https://github.com/Kartikverma2)  

Email: rajputkartikverma2@gmail.com

Linkedin: [Kartik verma Linkedin](https://www.linkedin.com/in/kartik-verma-2969a71ab)

---
