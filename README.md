# Secure V2V Communication System with Hardware-Accelerated Authentication and Encryption

A laboratory prototype for secure Vehicle-to-Vehicle (V2V) communication using ESP32-based vehicle nodes, LoRa wireless communication, a Python UART bridge, and a Zynq-7000 FPGA platform. The project combines message confidentiality, packet authentication, replay detection, and FPGA-assisted AES processing.

> **Project status:** The project report documents an end-to-end demonstration. The files currently present in this GitHub repository primarily contain the ESP32 transmitter-side firmware. The Python bridge, Vehicle B receiver firmware, FPGA RTL, Vivado project, and Vitis application are not included in this repository snapshot. See [Repository Contents](#repository-contents).

## 1. Project Overview

Vehicle-to-Vehicle communication allows nearby vehicles to exchange safety-related information such as emergency braking, collision warnings, engine alerts, and overspeed notifications. Since these messages may influence safety-related decisions, they must be protected against unauthorized disclosure, modification, spoofing, and replay.

This project develops a prototype communication and security-processing pipeline:

1. Vehicle A creates a structured safety message.
2. The ESP32 prepares the packet and applies AES-based encryption and HMAC authentication.
3. The packet is transmitted over a LoRa link.
4. Vehicle B receives the packet and forwards it to a PC through UART.
5. A Python bridge synchronizes and forwards the packet to the ZedBoard.
6. The Zynq processing system performs packet security checks and coordinates AES processing in programmable logic.
7. The original safety message is recovered only after the security checks succeed.

The project report records a successful demonstration using five representative safety messages.

## 2. System Architecture

```text
       VEHICLE A                                      VEHICLE B
  +------------------+                         +------------------+
  | Safety message   |                         | LoRa receiver    |
  | generation       |                         | ESP32            |
  | ESP32            |                         +--------+---------+
  | AES / HMAC       |                                  |
  | packet creation  |                                  | UART
  +--------+---------+                                  v
           | LoRa                                  +----+-----+
           +-------------------------------------->|   PC     |
                                                   | Python   |
                                                   | UART     |
                                                   | bridge   |
                                                   +----+-----+
                                                        |
                                                        | UART
                                                        v
                                               +--------+---------+
                                               | ZedBoard         |
                                               | Zynq-7000        |
                                               |                  |
                                               | Processing       |
                                               | System           |
                                               |   |              |
                                               |   +-- HMAC check |
                                               |   +-- Replay     |
                                               |   |   detection  |
                                               |   +-- AXI4-Lite  |
                                               |       interface  |
                                               |          |       |
                                               |          v       |
                                               |   +-------------+|
                                               |   | AES-128-CBC ||
                                               |   | RTL block   ||
                                               |   +-------------+|
                                               +--------+---------+
                                                        |
                                                        v
                                               Recovered safety
                                                    message
```

### Main modules

| Module | Responsibility |
|---|---|
| Vehicle A – ESP32 | Creates the safety message and prepares the secure packet |
| LoRa transmitter/receiver | Provides the wireless communication link between vehicle nodes |
| Vehicle B – ESP32 | Receives the wireless packet and forwards it over UART |
| Python UART bridge | Synchronizes the packet and forwards it from the PC to the ZedBoard |
| Zynq processing system | Coordinates packet verification, replay checks, and decryption |
| AES hardware accelerator | Performs AES-128-CBC processing in FPGA programmable logic |
| AXI4-Lite interface | Connects the AES accelerator to the Zynq processing system |

## 3. Security Mechanisms

The design addresses four principal security requirements.

| Security property | Mechanism | Purpose |
|---|---|---|
| Confidentiality | AES-128-CBC | Protects the safety-message payload |
| Authentication | HMAC-SHA256 | Checks whether the packet authentication value is valid |
| Integrity | HMAC verification | Detects modification of authenticated packet data |
| Replay protection | Timestamp and sequence-number checks | Identifies stale or repeated packets |

The receiver-side security sequence described in the report is:

1. **Authentication:** Verify the HMAC value.
2. **Freshness verification:** Check timestamp and sequence-number information to detect replayed packets.
3. **Decryption:** Decrypt the protected payload using AES-128.
4. **Message recovery:** Accept and display the recovered safety message after successful checks.

The prototype uses AES-128 in CBC mode. The report specifies a 128-bit key and a 16-byte initialization vector (IV).

> **Security note:** The firmware in this repository is a prototype, not a production key-management implementation. Do not use the demonstration key or fixed IV approach in a deployed system. A production design needs secure key provisioning, appropriate IV handling, and authentication that covers all security-critical packet fields.

## 4. Secure Packet Format

The project report specifies a fixed packet size of 91 bytes.

| Field | Size | Byte offsets |
|---|---:|---:|
| Vehicle ID | 2 bytes | 0–1 |
| Message | 17 bytes | 2–18 |
| Ciphertext | 16 bytes | 19–34 |
| Reserved | 16 bytes | 35–50 |
| HMAC-SHA256 | 32 bytes | 51–82 |
| Timestamp | 4 bytes | 83–86 |
| Sequence number | 4 bytes | 87–90 |
| **Total** | **91 bytes** | **0–90** |

The packet carries vehicle identification, the message field, encrypted payload, authentication data, and freshness information.

## 5. Hardware and Software Requirements

### Hardware

| Component | Description |
|---|---|
| ESP32 development boards | Vehicle-node processing |
| LoRa Ra-02 / SX1278 modules | Wireless communication |
| Digilent ZedBoard | FPGA-based security processing |
| Zynq-7000 device | xc7z020clg484-1 |
| PC | Runs the Python UART bridge |
| USB-UART connections | Connect the PC, vehicle node, and ZedBoard |

### Software and development tools

| Tool / technology | Usage |
|---|---|
| Arduino IDE | ESP32 firmware development |
| RadioLib | LoRa module interface |
| Mbed TLS | Software AES implementation used by the ESP32 firmware |
| Python | UART packet bridge |
| AMD/Xilinx Vivado 2025.2 | RTL simulation, synthesis, implementation, and bitstream generation |
| Vitis | Zynq embedded application development |
| Verilog RTL | AES hardware accelerator |
| AXI4-Lite | Processor-to-accelerator register interface |

## 6. FPGA-Based AES Accelerator

The project report describes an AES-128-CBC hardware accelerator implemented in RTL and integrated with the Zynq processing system.

| Parameter | Reported configuration |
|---|---|
| FPGA board | Digilent ZedBoard |
| FPGA device | xc7z020clg484-1 |
| Vivado IP | AES_HW_Accelerator_v1.0 |
| Block design | secure_v2v_bd |
| Processor interface | AXI4-Lite |
| Base address | 0x43C00000 |
| Address range | 64 KB |
| Configured clock | 20 MHz |
| Clock period | 50 ns |
| AES mode | AES-128-CBC |

The ESP32 firmware in this repository also contains a software AES implementation using Mbed TLS. That firmware-side software operation should not be confused with the separate FPGA RTL accelerator described in the report.

## 7. Reported Implementation Results

The following figures are taken from the project report and refer to the reported AES RTL implementation, not a complete resource measurement of every component in the integrated system.

### FPGA synthesis and timing

| Metric | Reported result |
|---|---:|
| RTL simulation | Passed |
| LUT utilization | Approximately 3,835 |
| Flip-flop utilization | Approximately 1,676 |
| Configured clock | 20 MHz |
| Worst Negative Slack (WNS) | +2.161 ns |
| Total Negative Slack (TNS) | 0 ns |
| Worst Hold Slack (WHS) | +0.014 ns |
| Setup / hold / pulse-width violations | None reported |

### Functional demonstration

The report records the following representative safety messages:

- EMG_BRAKE_000001
- ENGINE_ALERT_000
- COLLISION_WARN_0
- OVERSPEED_ALERT_
- SOS_ALERT_000005

The reported demonstration checklist includes successful HMAC validation, replay acceptance for valid packets, AES decryption, recovery of the original message, and a ZEDBOARD_DONE completion indication.

### Evaluation limitations

The report does not provide quantitative end-to-end latency, sustained throughput, or complete integrated FPGA resource measurements. The reported FPGA resource figures should therefore be interpreted as AES RTL-block results rather than full-system measurements.

## 8. Repository Contents

The current repository contains the following source files:

| File | Description |
|---|---|
| VLSI.ino | Main ESP32 transmitter-side execution sequence |
| config.h | Configuration constants and cryptographic settings |
| packet.h, packet.cpp | Secure packet structure and message/packet preparation |
| aes.h, aes.cpp | ESP32-side AES operations using Mbed TLS |
| hmac.h, hmac.cpp | HMAC-SHA256 generation |
| radio.h, radio.cpp | LoRa initialization and packet transmission using RadioLib |
| README.md | Project documentation |

### Important implementation note

The checked-in firmware snapshot is transmitter-oriented: its main sequence creates a message, encrypts it, generates an HMAC, serializes and transmits the packet, and then performs a local decryption operation. It does not, by itself, contain the complete Vehicle B-to-PC-to-ZedBoard receiver path described in the report.

In this firmware snapshot, the HMAC generation routine authenticates the first 16 bytes of ciphertext. The report describes timestamp and sequence-number checks in the receiver-side security pipeline. These details should not be interpreted as proof that every packet field is authenticated by the currently checked-in transmitter code.

The following implementation assets are described in the report but are not present in the current repository snapshot:

- Vehicle B receiver firmware
- Python UART bridge script
- FPGA AES RTL source and testbench
- Vivado project and block-design files
- Vitis embedded application source
- Complete hardware validation and demonstration assets

Add these files to the repository if you want others to reproduce the full end-to-end system from this GitHub project.

## 9. Running the Available ESP32 Firmware

The steps below apply to the transmitter-side Arduino firmware currently present in this repository.

### Prerequisites

- Arduino IDE
- ESP32 board support package
- RadioLib library
- Mbed TLS support available in the ESP32 Arduino environment
- ESP32 development board
- LoRa Ra-02 / SX1278 module

### Setup

1. Clone or download this repository.
2. Open VLSI.ino in Arduino IDE.
3. Ensure the header and source files are available in the same Arduino sketch/project.
4. Install the required ESP32 board package and RadioLib library.
5. Review the pin assignments and radio settings in radio.cpp and radio.h.
6. Review the configuration in config.h. Replace demonstration cryptographic material before any use beyond a controlled lab test.
7. Select the correct ESP32 board and COM port.
8. Compile and upload the firmware.
9. Open the Serial Monitor to inspect the transmitter-side execution output.

### Radio configuration in the source

The checked-in radio implementation configures the SX1278 for:

| Parameter | Value |
|---|---|
| Frequency | 433 MHz |
| Bandwidth | 125 kHz |
| Spreading factor | 9 |
| Coding rate | 4/7 |
| Sync word | 0x12 |
| Output power | 17 dBm |
| Preamble length | 8 |

The pin assignments are defined in the radio source files. Verify them against your actual wiring before powering the module.

> **Note:** The repository does not currently include all receiver-side and FPGA-side assets required to reproduce the complete end-to-end demonstration using only this repository.

## 10. Limitations and Future Improvements

The project is a laboratory prototype. The following improvements are recommended:

- Add the complete Vehicle B receiver firmware and Python UART bridge.
- Publish the AES RTL, testbench, Vivado project, and Vitis application.
- Authenticate all security-critical fields, including vehicle ID, timestamp, sequence number, and ciphertext.
- Replace fixed demonstration cryptographic material with secure key provisioning and key management.
- Use a secure authenticated-encryption construction, such as AES-CCM, in a future protocol revision.
- Test modified packets, invalid authentication tags, stale timestamps, and repeated sequence numbers.
- Measure end-to-end latency, throughput, and packet-loss behavior.
- Report complete integrated FPGA resource utilization, including LUT, FF, BRAM, and DSP usage where applicable.
- Extend the prototype to support multiple vehicle nodes and more realistic communication conditions.
- Evaluate the design against applicable automotive V2X standards before considering any deployment.

## 11. Project Team

**Institution:** Amrita Vishwa Vidyapeetham, Amrita School of Engineering, Chennai  
**Department:** Electronics and Communication Engineering

**Project title:** Design and FPGA Implementation of a Secure V2V Communication System with Hardware-Accelerated Authentication and Encryption

**Team members:**
- Gokul Kavin
- Evans L
- Dharshan

**Project supervisor:** Dr. Maran P.

## 12. Acknowledgement

We thank our project supervisor and the Department of Electronics and Communication Engineering, Amrita School of Engineering, Chennai, for their guidance and support throughout the development and evaluation of this project.

---

**Disclaimer:** This repository documents an academic proof-of-concept. It is not a certified automotive V2X security product and must not be used as-is in safety-critical or production vehicle systems.
