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

## Weight vs Thrust (estimated)

These are pre-build estimates. No parts have been weighed and no thrust test has been done yet.

### Weight

| Part | Qty | Total weight | Basis |
|---|---|---|---|
| 8520 coreless motor | 4 | 20.0 g | [Published, 5 g each](https://www.amazon.in/YoungRC-8520-Coreless-Propeller-Quadcopter/dp/B0BV6P4XYX) |
| 75 mm propeller | 4 | 4.0 g | Estimate |
| 1S 500 mAh LiPo | 1 | 12.0 g | Estimate |
| ESP32-C3 SuperMini | 1 | 2.0 g | [Published](https://www.tinkered.ai/components/esp32-c3-super-mini) |
| MPU6050 module | 1 | 2.1 g | [Published](https://www.beemong.com/product/gy-521-mpu-6050-module-gy-3-axis-acceleration-gyroscope-6-dof-module) |
| XT30 connector, mated pair | 1 | 1.7 g | [Published](https://vetco.net/products/vupn645_xt30_connector_male-female_pair) |
| Cut veroboard and small components | - | 8.0 g | Estimate |
| Wiring and solder | - | 4.0 g | Estimate |
| 3D printed frame | 1 | 12.0 g | Estimate |
| **All-up weight** | | **65.8 g** | |

### Thrust

| Case | Thrust per motor | Total thrust | Thrust-to-weight |
|---|---|---|---|
| Expected | 30 g | 120 g | 1.82 : 1 |

The 30 g figures come from a [buyer's estimate for a similar motor and propeller set](https://www.amazon.de/-/en/YoungRC-8520-Coreless-Propeller-Quadcopter/dp/B0BV6P4XYX), not a measurement of the motors used here.

## Bill of Materials (BoM):

| Part | Qty | Unit price (USD) | Total (USD) |
|---|---|---|---|
| [8520 Motor + 75mm propeller, pack of 4 (2 CW + 2 CCW)](https://www.daraz.pk/products/high-speed-37v-coreless-dc-motor-pair-with-75mm-propellers-53000-rpm-ideal-for-diy-drones-rc-helicopters-i724254749.html) | 1 | 4.35 | 4.35 |
| [3.7V 500mAh 20C LiPo battery](https://www.daraz.pk/products/30c-original-drone-battery-800mah-1200mah-18000mah-high-power-high-capacity-good-fly-drone-battery-i425458563-s2015306544.html) | 1 | 3.98 | 3.98 |
| [ESP32-C3 SuperMini](https://digilog.pk/products/esp32-c3-super-mini-development-board-in-pakistan) | 1 | 1.72 | 1.72 |
| [MPU6050 gyroscope module](https://epro.pk/product/mpu6050-gy-521-3-axis-analog-gyroscope-sensor-in-pakistan/) | 1 | 1.77 | 1.77 |
| [SI2300 N-channel MOSFET SOT-23](https://digilog.pk/products/si2300-2300-30v-3-6a-n-channel-smd-mosfet-sot-23) | 4 | 0.14 | 0.56 |
| [1N5819 Schottky diode](https://epro.pk/product/1n5819-schottky-barrier-diode-low-forward-voltage-high-speed/) | 4 | 0.04 | 0.16 |
| [6x8 double sided veroboard](https://epro.pk/product/6x8-double-sided-fr4-veroboard-pcb-in-pakistan/) | 1 | 0.91 | 0.91 |
| [USB LiPo charger, 3.7V, 300mA max](https://www.daraz.pk/products/usb-35mm-37v-42v-lithium-battery-charger-i116854289.html) | 1 | 2.28 | 2.28 |
| [470uF 16V electrolytic capacitor](https://epro.pk/product/470uf-16v-aluminum-electrolytic-capacitor/) | 1 | 0.05 | 0.05 |
| [100nF ceramic capacitor](https://epro.pk/product/0-1uf-100nf-100000pf-104-ceramic-capacitor-in-pakistan/) | 4 | 0.01 | 0.04 |
| [10k 1/4W resistor (pack of 12)](https://epro.pk/product/resistor-resistance-1-4w-quarter-watt-pack-of-12-pcs-each-1-ohm-to-2-2-ohm/) | 1 | 0.05 | 0.05 |
| [XT30 connector pair](https://epro.pk/product/xt30-male-female-connector-pair-in-pakistan/) | 2 | 0.50 | 1.00 |
| [Jumper wires male-female 10cm (pack of 40)](https://epro.pk/product/male-to-female-jumper-wires-20cm-40-pin-pin-to-hole-in-pakistan/) | 1 | 0.60 | 0.60 |
| 3D printed frame (Printing Legion) | 1 | 5.00 | 5.00 |
| Shipping: Daraz | - | - | 2.80 |
| Shipping: epro.pk | - | - | 0.90 |
| Shipping: digilog.pk | - | - | 1.30 |
| **Total** | | | **28.5** |