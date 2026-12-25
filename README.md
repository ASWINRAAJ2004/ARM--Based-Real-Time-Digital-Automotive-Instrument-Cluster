# ARM-Based Real-Time Digital Automotive Instrument Cluster

## Project Overview
This project implements an ARM-based real-time digital automotive instrument cluster using the LPC2129 microcontroller. It monitors important vehicle parameters and displays the information in real time.

## Features
- Real-time vehicle speed monitoring.
- Fuel level monitoring.
- Engine temperature monitoring.
- CAN communication between NodeA and NodeB.
- ADC-based sensor data acquisition.
- UART-based serial communication for monitoring.
- Digital display of automotive parameters.

## Hardware Requirements
- LPC2129 ARM7 Microcontroller
- CAN Transceivers
- Speed Sensor
- Fuel Level Sensor
- Temperature Sensor
- LCD Display
- UART Interface

## Project Structure

```text
ARM-Based-Digital-Automotive-Instrument-Cluster/
│
├── NodeA/
│   └── Source files
│
├── NodeB/
│   └── Source files
│
└── README.md
```

## Communication
CAN protocol is used for communication between NodeA and NodeB to exchange automotive sensor information.

## Development Tools
- Embedded C
- ARM7 (LPC2129)
- Keil / Embedded C Toolchain
- CAN Protocol
- UART
- ADC

## Objective
To develop a real-time digital automotive instrument cluster that monitors and displays essential vehicle parameters using embedded systems and CAN communication.

## Author
Developed as an Embedded Systems Project.
