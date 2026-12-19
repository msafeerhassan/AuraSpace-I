# AuraSpace I

## Project Overview

AuraSpace I is my first aerospace project. It is a simple, small, compact drone.

## Project Details

This drone utilizes 4 propellers to generate upward lift against downward force of weight. ESP32 NodeMCU is being used as its main controller. Communication with drone for movement is also via the WiFi based in the ESP32. A gyro sensor MPU6050 is being used for improving it's functionality. To reduce weight and cost, 4 MOSFETS are being used instead of ESC. A 3.7V Lithium Recharagable Battery will be used to power this. Motors being used are 720 Coreless with 55 mm propellers. The frame is supposed to be made with icecream sticks for reduced cost and weight.

## Funding

This project is being made under Hack Club's Throttle Program which will fund the cost of this project.

## Why I made this?

To begin my Aerospace Journey, there was a need for making a project simple enough to work, detailed enough to strengthen my understanding. Therefore, making a mini drone considering limitations of cost and skill level sounded a perfect project in this case. Upon making it's physical build, I will get to understand the concept of lift vs weight, balancing, control and air resistance in real-time.

## How will it work?

Firstly, the 3.7V will power all of the components including Motors, ESP32. Then, the firmware flashed inside ESP32 will begin a Web Page on Local IP Address and will create a WiFi Hotspot for connection. The Web Page will feature all of the controls of the drone including height, speed, movements. The MPU6050 will calibrate its zero offset and send data of roll, pitch and yaw to ESP32 over I2C. Then, the ESP32 will drive the Motors using IRLZ34N MOSFETs at 20kHz PWM. If the phone stops pinging drone for 1.5 seconds, all motors will shut off automatically to prevent uncontrolled movement and any collision.

# How to build this?

1. Order all the components from either the link given or any other store.
2. Wire them up as shown in Schematic Diagram.
3. Make the frame out of Ice Cream Sticks using 3D Model given or 3D Print it.
4. Flash the firmware inside ESP32, calibrate the constants for better results.

BOOM!! YOU JUST MADE A COOL DRONE :).

## Screenshots:

### Schematic Diagram: 

<img width="937" height="655" alt="Screenshot 2026-12-19 151459" src="https://github.com/user-attachments/assets/6faf1562-c81f-4c3e-ab29-366580b67561" />

### 3D Model of Frame:

<img width="573" height="541" alt="Screenshot 2026-12-18 190116" src="https://github.com/user-attachments/assets/026eac53-b43c-4177-bde5-f1f4531b19d8" />

### 3D Model of Assembly:

<img width="885" height="508" alt="Screenshot 2026-12-19 124326" src="https://github.com/user-attachments/assets/f9062621-ab85-4910-b0b6-7aec901f8659" />

## Bill of Materials (BoM):

| Part | Qty | Link | Unit Price |
| :--- | :---: | :--- | :---: |
| 720 Brushed Coreless Motor with 55mm Propellers | 4 | [epro.pk](https://epro.pk/product/720-brushed-motor-set-4pcs-7x20mm-coreless-motor-with-55mm-propellers/) | 3.62 |
| ESP32 NodeMCU WiFi Based Development Board | 1 | [epro.pk](https://epro.pk/product/esp32-nodemcu-wifi-based-development-board/) | 4.16 |
| MPU6050 Analog Gyroscope Sensor 3 Axis | 1 | [epro.pk](https://epro.pk/product/mpu6050-gy-521-3-axis-analog-gyroscope-sensor-in-pakistan/) | 1.77 |
| Rechargeable Li-Po Battery 3.7V 700mAh | 1 | [epro.pk](https://epro.pk/product/rechargeable-li-po-battery-3-7v-700mah-in-pakistan/) | 1.09 |
| 1N5819 Schottky Barrier Diode | 4 | [epro.pk](https://epro.pk/product/1n5819-schottky-barrier-diode-low-forward-voltage-high-speed/) | 0.14 |
| 6×8 Double Sided FR4 Veroboard | 1 | [epro.pk](https://epro.pk/product/6x8-double-sided-fr4-veroboard-pcb-in-pakistan/) | 0.9 |
| TP4056 Lithium Battery Charging Board 1A Type C | 1 | [epro.pk](https://epro.pk/product/tp4056-lithium-battery-charging-board-1a-type-c-in-pakistan/) | 0.18 |
| IRLZ34N N-channel MOSFET – 55V, 30A, Logic Level TO-220 Power Transistor | 4 | [digilog.pk](https://lite.digilog.pk/products/irlz34n-n-channel-mosfet-55v-30a-logic-level-to-220-power-transistor) | – |
| 10kΩ Pull-Down Resistor | 4 | Already Available | -- |
| Frame (ice cream sticks + rubber band + glue) | – | Custom (Products Already Available) | – |
| Shipping (epro.pk + digilog.pk) | – | – | 2.53 |
| **Total** | **–** | **–** | **14.4** |
