# Industrial Voltage Monitoring & GPS Telemetry System (dsPIC30F, SIM808 & C#)

**Development Timeline:** 2016 – 2017  
**Role:** Embedded Hardware, Firmware & Desktop Software Engineer  

An end-to-end **Industrial Voltage Monitoring & GNSS Telemetry System** engineered from scratch—spanning custom multi-rail PCB design, bare-metal C firmware built upon Microchip architectural specifications, and a real-time C# desktop monitoring client.

---

## 📌 System Overview

The system acquires multi-channel galvanically isolated AC/DC analog voltage signals, digital inputs, and GNSS coordinates/timestamps in real time. The embedded firmware encapsulates telemetry data into structured 78-byte binary UDP frames and streams them over 10/100 Ethernet to a host PC for live decoding and waveform visualization, with GSM/SMS fallback via SIM808.
```text
[Isolated Voltage & Digital Inputs] ──┐
                                      ├──► [dsPIC30F4011 MCU] ──(SPI)──► [ENC424J600 Ethernet] ──(UDP)──► [C# Desktop Client]
[SIM808 GNSS / GSM Module] ───────────┘
```
🛠 **1. Hardware Architecture (Schematic & PCB)**

• Microcontroller: Microchip dsPIC30F4011 (16-bit Digital Signal Controller running with PLLx16).
• Ethernet MAC/PHY: Microchip ENC424J600 (10/100 Base-T Ethernet controller interfaced via high-speed 16-bit SPI with isolated RJ45 magnetics).
• GNSS & GSM Module: SIM808 module interfaced via UART for real-time GNSS positioning/UTC time synchronization (+UGNSINF parsing) and SMS telemetry fallback.
• Galvanic Analog Front-End (AFE): 4-channel transformer-isolated analog inputs (T1–T4) paired with precision operational amplifiers (OP177GP) and Zener over-voltage protection (DB25 industrial connector).
• Industrial Power Supply: Multi-rail switching buck regulators (LM2576 series) providing isolated digital and symmetric analog rails with reverse-polarity and surge protection.

| PCB Top View | PCB Bottom View |
| :---: | :---: |
| ![PCB Top](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Hardware/Top%201.png) | ![PCB Bottom](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Hardware/Bottom%201.png) |
| **Analog Sampling Schematic** | **MCU & Ethernet Schematic** |
| ![Sampling Schematic](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Hardware/Sampling.png) | ![MCU Schematic](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Hardware/MCU.png) |

### Hardware Prototype & Industrial Enclosure

| Assembled Main PCB | Multi-Board Bench Testing | DIN-Rail Industrial Enclosure |
| :---: | :---: | :---: |
| ![Assembled PCB](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Hardware/PCB_Assembled.jpg) | ![Bench Testing](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Hardware/Multi_Board_Test.jpg) | ![Industrial Enclosure](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Hardware/Industrial_Enclosure.jpg) |


⚙️ **2. Bare-Metal Firmware (C / MPLAB X)**

Developed in C without an RTOS or high-level third-party networking libraries, implementing low-level hardware protocols strictly based on Microchip datasheets, Family Reference Manuals, and application notes:
• Custom 16-Bit SPI Driver (SPIConnection.c): Low-level register and SRAM buffer read/write routines tailored to the ENC424J600 SPI command set and timing specifications.
• ENC424J600 Ethernet Driver (ENC424J600.c): Register-level initialization, PHY link-status monitoring, circular RX buffer management (ERXST / ERXTAIL / PKTDEC), and TX SRAM packet transmission following Microchip's hardware programming guidelines.
• Custom Lightweight Network Stack (AppLayer.c, UDP.c):
	• Full DHCP client state machine (Discover → Offer → Request → Ack) for dynamic IP assignment.
	• ARP request/response handling for MAC address resolution.
	• Custom IPv4 & UDP packet encapsulation and header generation.
• SIM808 GNSS/GSM Driver (Sim908.c / UART ISR): AT-command state machine and interrupt-driven UART ring buffer (_U1RXInterrupt) for parsing GNSS UTC timestamps, latitude, and longitude.
• Real-Time Acquisition (PIC30F4011.c): Interrupt-driven 10-bit simultaneous ADC sampling (_ADCInterrupt), 32-bit timer scheduling (_T3Interrupt), and Change Notification digital inputs (_CNInterrupt).

💻 **3. Desktop Telemetry & Waveform Visualizer (C# WinForms)**

• Multi-Threaded UDP Engine: Listens on UDP Port 10124 for incoming 78-byte telemetry frames and transmits control commands on Port 10123.
• Binary Frame Decoder: Extracts the hardware MAC ID, parses ASCII GNSS timestamps and coordinates (Latitude/Longitude), and converts raw 16-bit ADC counts into calibrated AC voltage levels (e.g., 224.47 vAC).
• Synthesized Waveform Display: Rather than plotting raw high-speed ADC sample buffers directly, the GDI+ engine (600×300 grid) uses the received calibrated voltage level as the amplitude parameter to render a real-time synthesized sine wave, complete with interactive Scale, Frequency, and DC Offset controls.

| **C# Data Collector** |
| :---: |
| ![Live Demo](https://github.com/behzadasadiispahani/Industrial-Voltage-Monitoring-GPS-Telemetry/blob/main/Software/UI.jpg) |

📡 UDP Telemetry Packet Structure (78 Bytes)

The embedded device streams data to the host PC on UDP Port 10124. Each valid frame is at least 78 bytes long:

Byte Offset	Size	Field	Format / Description
0 – 5
	6 Bytes	Sync Header	Fixed 0x00 preamble
6 – 13
	8 Bytes	Device ID	Hardware MAC Address (Hex, e.g., 1EC0C2C6C4)
14 – 25
	12 Bytes	UTC Timestamp	ASCII formatted date & time (YYYY-MM-DD HH:mm:ss.fff)
26 – 43
	18 Bytes	Latitude	ASCII GNSS latitude
44 – 61
	18 Bytes	Longitude	ASCII GNSS longitude
62 – 69
	8 Bytes	Analog Inputs	4 × 16-bit ADC channels (Big-Endian)
70 – 77
	8 Bytes	Digital Inputs	4 × 16-bit Digital port states

