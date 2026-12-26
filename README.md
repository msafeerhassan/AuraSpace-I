# AuraSpace I

## Project Overview

AuraSpace I is my first aerospace project. It is a simple, small, compact drone.

## Project Details

This drone utilizes 4 propellers to generate upward lift against downward force of weight. ESP32 C3 SuperMini is being used as its main controller. Communication with drone for movement is via the WiFi based in the ESP32. A gyro sensor MPU6050 is being used for improving it's functionality, specifically making it self-levelling. To reduce weight and cost, 4 SI2300 MOSFETS are being used instead of ESC. A 3.7V 500mAh Lithium Recharagable Battery will be used to power this. Motors being used are 8520 Coreless with 75 mm propellers and the frame is 3D Printed.

## Funding

This project is being made under Hack Club's Throttle Program which will fund the cost of this project.

## Why I made this?

To begin my Aerospace Journey, there was a need for making a project simple enough to work, detailed enough to strengthen my understanding. Therefore, making a mini drone considering limitations of cost and skill level sounded a perfect project in this case. Upon making it's physical build, I will get to understand the concept of lift vs weight, balancing, control and air resistance in real-time.

## How will it work?

Firstly, the ESP32-C3 creates a WiFi hotspot and serves a web page to control drone (arm, stop, throttle, yaw, pitch and roll). The MPU6050 is calibrated at power on and sends tilt data to the ESP32 over I2C. The ESP32 combines it with commands from the web page and drives the motors through the MOSFETs using 20kHz PWM.

For safety, it only arms with throttle at zero and drone nearly level. The motors shut off if the drone tips past 60 degrees, the MPU6050 stops responding or the phone stops sending commands for 1.5 seconds.

## How to build this?

1. Order all the components from either the link given or any other store.
2. Wire them up as shown in Schematic Diagram.
3. 3D print the frame from CAD/Frame folder using PLA. Remove the supports after printing and it should weight approx. 9g.
4. Flash the firmware inside ESP32.
5. Do the props-off test, then fit the propellers.

BOOM!! YOU JUST MADE A COOL DRONE :).

## Wiring Notes

- Power: Battery +ve straight goes to SuperMini 5V and to the +ve of every motor. Battery -ve goes to the GND. No regulator like HT7333 or XC6206 is used because of their low ouput current.
- MPU6050: Mount it exactly flat for better calibration.
- USB: Never connect USB while battery is connected.
- Charging: Unplug the battery and charge it off the drone. Never leave it unattended and stop at 4.2V.

## Flashing Steps

1. Install the Arduino IDE.
2. In File > Preferences > Additional Board Manager URLs, add `https://espressif.github.io/arduino-esp32/package_esp32_index.json`.
3. In Boards Manager, install esp32 by Espressif Systems.
4. Open `Firmware/code.ino`.
5. Select Tools > Board > ESP32C3 Dev Module and set USB CDC On Boot to Enabled.
6. Disconnect the battery, plug in USB, select the port and click Upload. If it fails, hold BOOT, tap RESET, release BOOT and try again.
7. Unplug USB and connect the battery. Keep the drone still and level while it calibrates.
8. On your phone, connect to the WiFi AuraSpace I (password @ur@$p@ce).
9. Open `http://192.168.4.1` in the browser.

## Props-off Test
1. Tilt the right side down: Roll on the web page should be positive.
2. Tip the nose down: Pitch should be positive.
3. If not, change swapXY, signX or signY at the top of the code.
4. Arm, raise the throttle a little and tilt right: the right motors should speed up.
5. Check that M1 and M3 Spin clockwise and M2 and M4 counter-clockwise.

**You need 2 CW and 2 CCW motors and propellers.**
 
| Motor | Position | Spin | Pin |
|---|---|---|---|
| M1 | Front left | CW | GPIO0 |
| M2 | Front right | CCW | GPIO1 |
| M3 | Rear right | CW | GPIO3 |
| M4 | Rear left | CCW | GPIO4 |


## AI Disclosure

Gemini and Claude helped me with the Firmware.

## Screenshots:

### Schematic Diagram: 

<img width="1273" height="831" alt="Screenshot 2026-12-24 201208" src="https://github.com/user-attachments/assets/e5c57bcf-77ab-49c0-bd83-a9be47d5184e" />


### 3D Model of Frame:

<img width="722" height="515" alt="Screenshot 2026-12-25 105249" src="https://github.com/user-attachments/assets/ef8ba9d3-3541-43d6-a7e9-087d22f0ec9a" />


### 3D Model of Assembly:

<img width="1138" height="625" alt="Screenshot 2026-12-25 114802" src="https://github.com/user-attachments/assets/d5b44961-7886-4dae-8110-a4e0ba92dcf0" />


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
| 3D printed frame | 1 | 9.0 g | Estimate |
| **All-up weight** | | **62.8 g** | |

### Thrust

| Thrust per motor | Total thrust | Thrust-to-weight |
|---|---|---|
| 30 g | 120 g | 1.82 : 1 |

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
