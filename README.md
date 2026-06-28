# 8051-Based Digital Electronic Safe Locker System

An embedded security framework utilizing an AT89C51 microcontroller to simulate an electronic combination lockbox safe. The system manages user entry via a 4x3 matrix keypad, tracks attempts, displays operations on a 20x4 character LCD, and interfaces a stepper motor acting as the electronic door deadbolt latch mechanism.

## 🚀 Features
- **Keypad Entry Validation:** Processes user code entry against a preset configuration integer (`1357`).
- **Visual Status Terminal:** Drives a 20x4 display terminal updating status commands dynamically.
- **Dynamic Latch Control:** Sequentially activates a 4-phase stepper motor to precisely handle `Unlock` and `Lock` mechanics.
- **Anti-Tamper Lockout Security:** Monitored alert registers trigger structural loop limits blinking error flags if an intruder presents 3 consecutive invalid authorization strings.

---

## 🛠️ System Components & Hardware Architecture

| Component | Function | Connection Pin (AT89C51) |
| :--- | :--- | :--- |
| **AT89C51** | Central Microcontroller Core | Main Processing Unit |
| **4x3 Matrix Keypad** | Hardware User Interface Input | Rows: `P3.0` to `P3.3` \| Columns: `P2.5` to `P2.7` |
| **LM041L (20x4 LCD)** | System Status Readout Display | Data: `P1.0` - `P1.7`, RS: `P3.5`, RW: `P3.6`, EN: `P3.7` |
| **Stepper Motor** | Electronic Door Latch Simulation | Coils/Phases: `P0.0` to `P0.3` via Pull-Up network |
| **LED Indicators / Buzzer** | Access Granted (Green) / Access Denied (Red) | Red LED: `P2.3` \| Green LED: `P2.4` |

---

## 📊 Operational System States

| Trigger Event | Visual Feedback Layout | Hardware Output Execution |
| :--- | :--- | :--- |
| **Correct Password Entered** | `Access granted - WELCOME` | Green LED High + Stepper Motor steps forward to Unlock |
| **Incorrect Password (< 3 Tries)** | `Wrong pass - Access denied` | Red LED Pulses High briefly + Input pointer registers reset |
| **3 Consecutive Failures** | `ACCESS BLOCKED - 3 Wrong pass` | Infinite System Trap Loop + Red LED persistently flashes |
| **`*` Key Pressed (When Unlocked)**| `--DOOR LOCKED--` | System resets status registers + Stepper Motor runs reverse |

---

## 📁 Repository Structure
* `main.c` - Embedded C Firmware (Keil C51 Compiler matching setup architectures)
* `schematic.DSN` - Proteus Workspace Circuit Design file 
* `Screenshot.png` - Visual proof capture of active system simulation layout

---

## ⚙️ How to Run the Simulation
1. Download or clone this project repository into a working workspace folder.
2. Open the circuit layout schematic file inside **Proteus Suite**.
3. Target build your `.c` source files using the **Keil $\mu$Vision IDE** engine toolsets to generate your runtime execution binary file format (`.hex`).
4. Load the generated hex file straight into the properties field mapping window of the AT89C51 schematic logic symbol component block.
5. Hit the **Run Simulation** canvas button layout workspace icon at the bottom corner bar to begin pressing the key panel options via mouse-click actions!
