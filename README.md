# INTRODUCTION
This project implements an indoor air quality monitor which is powered by energy harvested from indoor light. 
It measures and displays CO<sub>2</sub> concentrations and provides a visual and audible alert once the CO<sub>2</sub> threshold
of 1000 ppm is reached. The measurement interval is five minutes, and the device can maintain this interval at illuminance levels as low as 300 lx.

## Components used:

- STM32 NUCLEO-L452RE-P
- CozIR-Blink CO<sub>2</sub> sensor
- Waveshare 2.13" E-Paper Display (V4)
- e-peas AEM10941 PMIC Evaluation Board (EVK10941M)
- Photovoltaic module LL200-2.4-75
- Double-cell supercapacitor Schurter 3-153-424
- RTC backup battery CR2032 3V
- Piezoelectric buzzer JOY-IT KY-012

### Components used for the sensor's required external circuitry:
- 2 × 4.7 kΩ axial-leaded resistors as pull-ups for the sensor's I²C lines
- DMG2301L-7 P-channel MOSFET for switching the sensor's power supply


## Navigation
For the detailed wiring of the components, refer to the `Layout and Schematic` folder.
For the source code, refer to the `CO2Monitor` folder.