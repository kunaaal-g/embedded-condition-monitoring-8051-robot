# Embedded Condition Monitoring System for a 4-DOF Industrial Robotic Manipulator

An AT89C51-based embedded condition-monitoring proof of concept, implemented in Embedded C and verified through Proteus simulation.

## Project overview

This project demonstrates the decision and operator-indication part of a condition-monitoring unit for Joint 3 (J3) of a 4-DOF industrial robotic manipulator. Three push buttons represent current, temperature and vibration condition inputs. The AT89C51 reads these active-LOW inputs and classifies the joint condition as **NORMAL**, **WARNING** or **FAULT**.

The output interface consists of a 16×2 LCD in 4-bit mode, green/yellow/red status LEDs, and a buzzer driven through a BC547 transistor.

> **Important scope note:** The buttons are input simulators, not physical sensors. The Proteus simulation verifies firmware decision logic and the output interface; it does not validate real sensor measurement accuracy or real-world machine health.

## Features

- AT89C51 (8051-family) microcontroller
- Embedded C firmware for Keil C51
- Active-LOW inputs representing current, temperature and vibration conditions
- NORMAL / WARNING / FAULT state classification
- 16×2 LCD interfacing in 4-bit mode
- Three status LEDs and transistor-driven buzzer
- Proteus 8 Professional circuit simulation
- Fault-cause message and fault-count display

## System architecture

1. Three condition switches connect to P3.0, P3.1 and P3.2.
2. The firmware reads the active-LOW inputs and evaluates the active condition pattern.
3. LCD control/data signals use P2.0, P2.1 and P2.4–P2.7.
4. Green, yellow and red LEDs are driven from P1.0, P1.1 and P1.2.
5. P3.3 drives the BC547 buzzer stage through a 1 kΩ base resistor.

## Pin assignment

| Function | AT89C51 pin / port |
|---|---|
| LCD RS | P2.0 |
| LCD E | P2.1 |
| LCD D4–D7 | P2.4–P2.7 |
| Green LED | P1.0 |
| Yellow LED | P1.1 |
| Red LED | P1.2 |
| Current input | P3.0 |
| Temperature input | P3.1 |
| Vibration input | P3.2 |
| Buzzer driver | P3.3 |

## Components

- AT89C51 microcontroller
- 11.0592 MHz crystal and two 33 pF capacitors
- 16×2 LCD (LM016L / HD44780-compatible)
- Three LEDs and 200 Ω current-limiting resistors
- Push buttons and 10 kΩ pull-up resistors
- BC547 NPN transistor and 1 kΩ base resistor
- 10 kΩ LCD contrast potentiometer
- +5 V supply and reset network

## Software and simulation tools

- Keil µVision / Keil C51 compiler
- Proteus 8 Professional (ISIS / VSM)
- Embedded C

## Repository structure

```text
.
├── README.md
├── src/
│   └── embedded_condition_monitoring.c
├── docs/
│   └── project_report.docx
├── figures/
│   └── images extracted from the report
└── simulation/
    └── add Proteus project files here
```

## Build and simulate

1. Open Keil µVision and create a project targeting **AT89C51**.
2. Add `src/embedded_condition_monitoring.c` to the project.
3. Configure the target clock as **11.0592 MHz** and enable HEX-file generation.
4. Build the project and resolve any compiler errors.
5. In Proteus, assemble the circuit using the pin assignment above.
6. Load the generated HEX file into the AT89C51 model and set its clock to 11.0592 MHz.
7. Run the simulation and operate the current, temperature and vibration switches.

The original report describes the Keil and Proteus workflow in Chapter 6.

## Expected simulation behaviour

| Input condition | Expected state / indication |
|---|---|
| No input active | NORMAL; green LED; buzzer off |
| Current input active | FAULT; red LED; buzzer on |
| Temperature input active | WARNING; yellow LED; buzzer off |
| Vibration input active | WARNING indication; output escalation follows the firmware's active-input count logic |

The report's Proteus captures and observed results are included in the `figures/` directory and documented in Chapter 7 of the report.

## Limitations

- Push buttons substitute for current, temperature and vibration sensors.
- No analogue signal conditioning, ADC, calibration or sensor accuracy testing is included.
- Only Joint 3 is monitored.
- No data logging, trend analysis, PLC communication or robot shutdown function is implemented.
- The circuit is a simulation-based proof of concept, not a safety-rated interlock.
- The report notes that the LED drive arrangement should be reviewed for a physical AT89C51 implementation; hardware current-drive constraints must be addressed before building a real board.

## Future work

- Integrate suitable current, temperature and vibration sensors.
- Add signal conditioning, ADC conversion, filtering and calibration.
- Derive thresholds from measured baseline data.
- Extend monitoring to all four manipulator joints.
- Add event logging and serial / PLC communication.
- Build and validate the circuit on hardware with calibrated instruments.

## Project details

- **Subject:** Embedded System Design
- **Department:** Mechatronics Engineering
- **Institution:** SVPM's College of Engineering, Malegaon (Bk.), Baramati
- **Academic year stated in report:** 2026–2027
- **Supervisor stated in report:** Prof. V. N. Matkar

## Contributors and attribution

The submitted academic report lists Kunal Nitin Gadhave, Shankar Bharat Bhoite and Sahil Vijay Kadam as project submitters. Please retain accurate attribution and confirm contributor permissions before publishing source material under an open-source licence.

## Disclaimer

This repository documents an academic simulation project. It is not intended for direct deployment on industrial machinery. Real deployment requires sensor validation, electrical design review, hardware testing and appropriate machine-safety engineering.
