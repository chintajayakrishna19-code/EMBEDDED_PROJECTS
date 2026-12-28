# DAS Project – Embedded System Monitoring

## 📌 Project Overview

This project is an embedded-based monitoring system developed using the **ARM7 LPC21xx microcontroller**.

The system monitors different environmental and machine parameters using multiple sensors. It detects abnormal conditions and displays the sensor readings and system status through UART communication and an LCD display.

The project uses ADC, SPI, I2C, UART, and timer interrupt peripherals for sensor interfacing and data monitoring.

## 🎯 Features

- Temperature monitoring
- Light intensity monitoring using LDR
- Flame detection
- Vibration detection
- Potentiometer voltage monitoring
- Real-time clock (RTC) for date and time display
- LCD interfacing in 4-bit mode
- UART serial communication at 9600 baud rate
- ADC interfacing for analog sensor readings
- MCP3204 external ADC interfacing using SPI
- I2C communication for RTC
- Timer interrupt-based monitoring
- LED indication for safe and danger conditions

## 🛠️ Hardware Requirements

- ARM7 LPC21xx Microcontroller
- Temperature Sensor
- LDR Sensor
- Flame Sensor
- Vibration Sensor
- Potentiometer
- MCP3204 ADC
- RTC Module
- 16x2 LCD Display
- LEDs
- UART Communication Interface
- Power Supply

## 💻 Software Requirements

- Embedded C
- Keil µVision IDE
- ARM7 LPC21xx Device Support
- Flash Magic (for programming the microcontroller)

## ⚙️ Communication Protocols

| Protocol | Application |
|---|---|
| UART | Serial communication |
| SPI | MCP3204 ADC interfacing |
| I2C | RTC interfacing |
| ADC | Analog sensor interfacing |
| Timer Interrupt | Periodic monitoring |

## 📂 Project Structure

```text
DAS-PROJECT/
│
├── main.c
├── header.h
├── adc_init.c
├── mcp3204_driver.c
├── spi0_init.c
├── i2c_init.c
├── rtc_init.c
├── timer1_init.c
├── uart0_driver.c
├── 4bit_lcd_driver.c
└── delay.c
```

## 🔍 Working Principle

1. The microcontroller initializes all required peripherals.
2. The temperature sensor reading is acquired through the internal ADC.
3. The LDR and potentiometer readings are acquired through the MCP3204 external ADC.
4. The flame sensor detects fire conditions.
5. The vibration sensor monitors machine vibration.
6. The RTC provides real-time date and time information through I2C.
7. Sensor readings and system status are transmitted through UART.
8. The LCD displays real-time clock information.
9. LEDs indicate safe and danger conditions.

## 📊 System Monitoring

The system monitors the following parameters:

| Sensor | Monitoring Function |
|---|---|
| Temperature Sensor | Temperature and safety status |
| LDR | Light intensity level |
| Flame Sensor | Fire detection |
| Vibration Sensor | Vibration detection |
| Potentiometer | Voltage level |
| RTC | Date and time |

## 🚀 Applications

- Industrial machine monitoring
- Environmental monitoring
- Fire detection systems
- Equipment safety monitoring
- Embedded automation systems

## 👨‍💻 Development

This project is developed using Embedded C programming for the ARM7 LPC21xx microcontroller.

It demonstrates peripheral interfacing, sensor data acquisition, serial communication, interrupt handling, and real-time monitoring.
