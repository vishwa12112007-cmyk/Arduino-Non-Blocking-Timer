Arduino Non-Blocking Timer Project

Introduction

This project demonstrates non-blocking programming using Arduino Uno, an LDR sensor and an LED.

Features

- Timer1 hardware interrupt generates a 1 ms timer tick.
- LDR sensor is read every 100 ms.
- LED responds to sensor readings.
- Serial Monitor reports status every 1000 ms.
- No delay() is used in the main loop.

Components

- Arduino Uno
- LDR sensor
- LED
- 220-ohm resistor

Working Principle

The Timer1 interrupt maintains a millisecond counter. The main loop checks this counter to schedule sensor readings and Serial Monitor updates at different intervals.

Simulation

The project can be tested using Wokwi.

Expected Result

The LED switches ON or OFF depending on the LDR reading.
