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
14. [Project Demonstration](#ProjectDemonstration)
15. [log file](#logfile)


    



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

| Component | Purpose |
|-----------|---------|
| LPC2148 ARM7 Development Board | Main controller |
| 16×2 LCD | Display system status |
| 4×4 Matrix Keypad | Visitor ID and password input |
| GPIO Switch SW1 | Visitor entry |
| GPIO Switch SW2 | Visitor exit |
| SW3 / EINT1 | Administrator request |
| RTC Crystal (32.768 kHz) | RTC clock source |
| MAX232 | UART voltage-level interfacing |
| PC Serial Terminal | Monitoring transaction logs |
| Regulated Power Supply | Hardware operation |

## 4. Software Requirements
- Embedded C
- Keil µVision IDE
- LPC2148 Microcontroller
- Register-level Programming
- UART Serial Terminal

 ## 5. System Architecture
 The LPC2148 acts as the central controller and coordinates all connected peripherals.

## Input Modules:
- 4×4 Matrix Keypad
- Entry and Exit GPIO Switches
- Administrator Interrupt Switch
## Processing Modules:
- Flash-based Visitor ID Database
- RTC Module
- GPIO and Keypad Interface
- Timer and Interrupt Controller
- Visitor Record Management
## Output Modules:
- 16×2 LCD Display
- UART0 Serial Communication
- PC Serial Terminal
  
## 6. Hardware Connections - - LPC2148 Pin Configuration

| Interface | LPC2148 Pin |
|-----------|-------------|
| SW1 – Entry | P0.18 |
| SW2 – Exit | P0.19 |
| SW3 – Administrator | P0.3 / EINT1 |
| Keypad Rows | P1.16–P1.19 |
| Keypad Columns | P1.20–P1.23 |
| UART0 TX | P0.0 |
| UART0 RX | P0.1 |
| LCD Data D0–D7 | P0.8–P0.15 |
| LCD RS | P0.16 |
| LCD EN | P0.17 |
| LCD RW | GND |
| RTC | Internal RTC |

## 7. Working Principle

- Step 1: System Initialization

  Initialize LCD, GPIO, keypad, RTC, timers, EINT1/VIC and UART0. Display the system-ready message.

- Step 2: Visitor Identification

  The visitor enters a four-digit ID using the keypad. The entered ID is checked against the predefined Flash database.

- Step 3: Visitor Entry

  After successful ID validation, the visitor presses SW1. The system records the entry timestamp, updates visitor status and increments occupancy.

- Step 4: Visitor Exit

  The visitor enters the authorized ID and presses SW2. The system records the exit timestamp, calculates visit duration and decrements occupancy.

- Step 5: Administrator Authentication

  Pressing SW3 generates an EINT1 interrupt and opens the administrator password prompt. The administrator must enter the correct password to access configuration   mode.

- Step 6: RTC Configuration

  After successful authentication, the administrator can configure the RTC date and time using the keypad. Invalid date and time values are rejected.

- Step 7: UART Logging

  The system transmits visitor entry, exit, unauthorized access, administrator authentication and RTC update events through UART0 to a PC.

## 8. Keypad Operations

| Key | Function |
|-----|----------|
| 0–9 | Enter visitor ID, password or RTC values |
| # | Confirm input |
| * | Clear / Cancel input |
| 1 / 2 | Administrator date / time menu |
| D | Exit administrator mode |

## 9. Main Features
- Flash-based authorized visitor validation.
- Visitor entry and exit tracking.
- Duplicate entry prevention.
- Invalid exit detection.
- Real-time timestamp recording.
- Password-protected administrator access.
- RTC date and time configuration.
- LCD-based monitoring.
- UART0-based serial event logging.
- Occupancy and visit duration calculation.
- EINT1 external interrupt handling.

## 10. Validation and Testing

The following operations are considered during system testing:

| Test Case | Expected Result |
|-----------|-----------------|
| Authorized Visitor ID | Access accepted |
| Unauthorized Visitor ID | Access rejected |
| Valid ID + SW1 | Entry recorded |
| Duplicate Entry | Operation rejected |
| Valid ID + SW2 | Exit and duration recorded |
| Visitor Not Inside + SW2 | Operation rejected |
| SW3 Administrator Request | Password prompt displayed |
| Incorrect Password | Access denied |
| Three Failed Attempts | Temporary lockout |
| Correct Password | RTC configuration enabled |
| Invalid Date / Time | Configuration rejected |
| RTC Update | Updated values logged |

## 11. Advantages

- Prevents unauthorized visitor ID registration.
- Avoids duplicate entry and invalid exit operations.
- Provides standalone monitoring using LCD and keypad.
- Restricts RTC configuration to authenticated administrators.
- Maintains visitor occupancy and visit duration.
- Provides timestamped logs for monitoring and auditing.
- Uses modular Embedded C programming.

## 12. Limitations

- Authorized visitor IDs are predefined in Flash memory.
- Adding or removing IDs requires firmware modification.
- Visitor records stored in RAM are lost after reset.
- Historical logs require PC-side capture.
- No remote administration in the basic implementation.

## 13. Hardware Implementation and Testing

- The SmartGate system was implemented on an LPC2148 development board using Embedded C.
- The hardware interfacing includes the LCD, matrix keypad, GPIO switches, RTC and UART communication modules.
- The system was tested for visitor ID validation, entry and exit operations, administrator authentication and RTC configuration.

## 14.Project Demonstration
## step1:
- This was like welcome message i.e SMARTGATE READY

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/7e6a21d2-6ae9-403d-b291-9e096d65e729" />

## step2:
- This is the information about in and out i.e SW1 and SW2

  <img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/983e6faa-c5b2-4af7-9301-74bf08c61011" />

## step3:
- This shows the initial state of the program like just display Time - day - date - visitors

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/58d1d0a9-1933-483e-ad98-ae65cd8e0ca1" />

## step4:
- when you press switch1 then its asking ENTER VISITOR ID  - eg= 1001

<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/d3234260-8c8a-4ab6-a3e3-d43a153cd596" />

## step5:
- if entry is valid it shows ENTRY SUCCESS
  
<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/54176041-cc6f-4021-8f1d-cd274e84abaa" />

## step6:
- prevoius 1001 id was valid entry means that id was IN after now we exit that ID. SW2 for exit(out)

  <img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/d430c3c7-e8aa-43fd-b4f4-a25afebcf8ef" />
## step7:
- now after exit succes its show duration
  
  <img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/78be1762-b079-418f-b3e1-97ef0af07a58" />

## step8:
- We have an option like admin request, for admin SW3 is pressed if SW3 is pressed its asking for password ,then enter the password
  
<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/12cf0872-8493-4059-9920-2daa51ad1f78" />

## step9:
- ADMIN option has chance to modify or change DATE,TIME,EXIT
- 1 for DATE  2 for TIME   3 for EXIT
  
<img width="1280" height="963" alt="image" src="https://github.com/user-attachments/assets/bf699f95-85eb-4fb2-869b-68d802745740" />

## 15.logfile :

- which will be the like a blueprint of the project outcome
  
  <img width="542" height="891" alt="image" src="https://github.com/user-attachments/assets/7635fd32-e3c8-4219-ac39-0e8064b2af77" />
  <img width="437" height="906" alt="image" src="https://github.com/user-attachments/assets/5c626e2d-5da1-497d-9a46-d06a068425ef" />
  <img width="541" height="883" alt="image" src="https://github.com/user-attachments/assets/406d0d09-d1e5-4ffc-a582-f37a90a0ab73" />
  <img width="505" height="906" alt="image" src="https://github.com/user-attachments/assets/d2217315-57de-432d-be73-f463993a94f9" />
