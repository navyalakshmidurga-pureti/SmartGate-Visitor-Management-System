## SmartGate – Authorized Visitor Management System with Password-Protected RTC Configuration

## Table of contents:
1. [Project Overview](#1.ProjectOverview)
2. [Objectives](#2.Objectives)
3. [Hardware Components](#HardwareComponents)
4. [Software Requirements](#SoftwareRequirements)
5. [System Architecture](#SystemArchitecture)
    - [InputModules:](#InputModules)
    - [Processing Modules:](#ProcessingModules)
    - [Output Modules:](#OutputModules)
6. [Hardware Connections](#HardwareConnections)
7. [Working Principle](#WorkingPrinciple)
8. [Keypad Operations](#KeypadOperations)
9. [Main Features](#MainFeatures)
10. [Validation and Testing](#ValidationandTesting)
11. [Advantages](#Advantages)
12. [Limitations](#Limitations)
13. [Hardware Implementation and Testing](#HardwareImplementationandTesting)



## 1.Project Overview
- SmartGate is an LPC2148-based Authorized Visitor Management System developed using Embedded C. The system provides secure visitor entry and exit management by validating predefined visitor IDs stored in Flash program memory.
- It uses a 4×4 matrix keypad for visitor ID and administrator password input, GPIO switches for entry and exit registration, and an internal Real-Time Clock (RTC) for recording timestamps.
- A password-protected administrator mode allows authorized configuration of RTC date and time through an external interrupt (EINT1). A 16×2 LCD displays system information, while UART0 communicates timestamped visitor activity logs to a PC.

## 2.Objectives
 - Validate visitor IDs against predefined authorized IDs.
 - Register visitor entry and exit operations.
 - Prevent duplicate entries and invalid exit operations.
 - Maintain visitor occupancy and calculate visit duration.
 - Implement password-protected administrator authentication.
 - Allow secure RTC date and time configuration.
 - Display visitor status and system messages on LCD.
 - Transmit timestamped transaction logs through UART0.

## 3. Hardware Components
| Left Align | Center Align | Right Align |
|:-----------|:------------:|------------:|
wdnkejbck      ne d eh
