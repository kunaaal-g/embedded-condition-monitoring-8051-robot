# Embedded Condition Monitoring System for a 4-DOF Industrial Robotic Manipulator

An AT89C51-based embedded condition-monitoring proof of concept, implemented in Embedded C and verified through Proteus simulation.

## Project Overview

This project demonstrates an embedded condition-monitoring unit designed for Joint 3 (J3) of a 4-DOF industrial robotic manipulator.

The system uses an AT89C51 microcontroller to monitor three simulated condition inputs:

- Motor current
- Temperature
- Vibration

Based on the input conditions, the firmware classifies the joint state into three categories:

- **NORMAL**
- **WARNING**
- **FAULT**

The system communicates its status through a 16×2 LCD, three status LEDs and an audible buzzer driven using a BC547 transistor.

> **Important:** Push buttons are used to simulate condition inputs instead of actual sensors. The project verifies the embedded decision logic and output interface through simulation, not real-world sensor measurement accuracy.

## Key Features

- AT89C51 (8051-family) microcontroller.
- Embedded C firmware using Keil C51.
- Active-LOW condition inputs.
- Three-state condition classification.
- 16×2 LCD interfacing in 4-bit mode.
- Green, yellow and red LED indicators.
- BC547 transistor-based buzzer driver.
- Proteus 8 Professional circuit simulation.
- Fault-cause messages and fault-count display.

## System Architecture

The system follows this sequence:

1. Condition inputs are provided through three push buttons.
2. The AT89C51 reads the inputs through Port 3.
3. Embedded C firmware evaluates the active input conditions.
4. The controller determines the operating state.
5. The LCD displays the condition and its cause.
6. LEDs and the buzzer provide visual and audible alerts.

## Hardware Components

| Component | Specification |
|---|---|
| Microcontroller | AT89C51 |
| Crystal | 11.0592 MHz |
| LCD | 16×2 LM016L |
| Transistor | BC547 NPN |
| LEDs | Green, Yellow, Red |
| Push Buttons | Normally Open |
| Pull-up Resistors | 10 kΩ |
| LED Resistors | 200 Ω |
| Buzzer Base Resistor | 1 kΩ |
| Power Supply | +5 V DC |
| Contrast Potentiometer | 10 kΩ |

## Microcontroller Pin Configuration

| Function | AT89C51 Port |
|---|---|
| LCD RS | P2.0 |
| LCD Enable | P2.1 |
| LCD Data D4–D7 | P2.4–P2.7 |
| Green LED | P1.0 |
| Yellow LED | P1.1 |
| Red LED | P1.2 |
| Current Input | P3.0 |
| Temperature Input | P3.1 |
| Vibration Input | P3.2 |
| Buzzer Driver | P3.3 |

## Software and Simulation Tools

- **Programming Language:** Embedded C
- **IDE and Compiler:** Keil µVision / Keil C51
- **Circuit Design and Simulation:** Proteus 8 Professional
- **Controller Architecture:** 8051

## Operating Conditions

| Condition | LCD / Indicator | Buzzer |
|---|---|---|
| No active input | NORMAL – Green LED | OFF |
| Current input active | FAULT – Red LED | ON |
| Temperature input active | WARNING – Yellow LED | OFF |
| Vibration input active | WARNING indication; severity depends on active-input count | Depends on firmware logic |

## How to Build and Simulate

### Step 1: Compile the Embedded C Program

1. Open Keil µVision.
2. Create a new project and select AT89C51.
3. Add `src/embedded_condition_monitoring.c`.
4. Configure the clock frequency to 11.0592 MHz.
5. Enable HEX file generation.
6. Build the project.

### Step 2: Simulate in Proteus

1. Open Proteus 8 Professional.
2. Recreate the circuit using the component and pin configuration documented in this repository.
3. Load the generated HEX file into the AT89C51 component.
4. Set the microcontroller clock to 11.0592 MHz.
5. Start the simulation.
6. Operate the condition-input switches and observe the LCD, LEDs and buzzer response.

## Repository Structure

```text
embedded-condition-monitoring-8051-robot/
│
├── README.md
│
├── src/
│   └── embedded_condition_monitoring.c
│
├── docs/
│   └── project_report.docx
│
├── figures/
│   └── Project diagrams and simulation images
│
└── simulation/
    └── Proteus project files (if available)
```

## Simulation Results

The project report documents the following observed simulation conditions:

- Normal operating condition.
- Current fault condition.
- Temperature warning condition.
- Vibration warning condition.

The LCD messages and LED indications were observed in Proteus simulation.

These results demonstrate the firmware decision logic and output interface. They do not establish real sensor accuracy or industrial fault-detection performance.

## Limitations

- Push buttons are used instead of physical current, temperature and vibration sensors.
- No ADC or analogue signal-conditioning stage is implemented.
- Only Joint 3 is monitored.
- No real-time sensor data logging or trend analysis is included.
- The system does not control or automatically stop the robot.
- The circuit is not a safety-rated industrial protection system.
- Physical hardware implementation requires electrical design review and validation.

## Future Scope

- Integration of actual current, temperature and vibration sensors.
- ADC interfacing and signal conditioning.
- Sensor calibration and noise filtering.
- Monitoring all four robotic manipulator joints.
- Event logging and serial communication.
- PLC or industrial monitoring-system integration.
- Hardware implementation and experimental validation.

## Project Information

- **Project:** Embedded Condition Monitoring System for a 4-DOF Industrial Robotic Manipulator
- **Subject:** Embedded System Design
- **Department:** Mechatronics Engineering
- **Institution:** SVPM's College of Engineering, Malegaon (Bk.), Baramati
- **Academic Year:** 2026–2027
- **Project Supervisor:** Prof. V. G. Matkar

## Contributor

- Kunal Nitin Gadhave


## Disclaimer

This is an academic simulation-based proof of concept. It is not intended for direct deployment in industrial machinery. Actual implementation requires validated sensors, appropriate electrical protection, hardware testing and machine-safety assessment.
