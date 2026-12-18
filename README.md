# Smart Weather Monitoring System using STM32

## Project Overview

The Smart Weather Monitoring System is an embedded system developed using the STM32F401RBT6 microcontroller. It monitors environmental parameters using sensors and communicates collected data through an ESP8266 Wi-Fi module.

The project aims to monitor temperature, humidity, and soil moisture for applications such as greenhouse monitoring and smart agriculture.

## Hardware Components

- STM32F401RBT6 Microcontroller
- LM35 Temperature Sensor
- DHT22 Temperature and Humidity Sensor
- Soil Moisture Sensor
- ESP8266 Wi-Fi Module
- Relay Module
- Water Pump

## Software and Development Tools

- STM32CubeIDE
- Embedded C
- STM32 HAL / Register-Level Programming
- Git and GitHub

## Communication Interfaces and Peripherals

- ADC – Reading analog sensor values
- UART – Communication between STM32 and ESP8266
- GPIO – Controlling external devices
- Wi-Fi – Sending monitoring data through ESP8266

## Project Features

- Temperature monitoring using LM35.
- Temperature and humidity monitoring using DHT22.
- Soil moisture monitoring using an analog soil moisture sensor.
- Wireless communication using ESP8266.
- Relay-based pump control.

*Note: Features are being implemented and tested progressively. Refer to the source code for the current implementation status.*

## Project Structure


Smart-Weather-Monitoring-STM32/
│
├── Core/
│   ├── Inc/
│   └── Src/
│
├── Drivers/
├── Middlewares/
├── WEATHER_MONITER.ioc
├── .project
├── .cproject
└── README.md


## Getting Started

1. Clone or download this repository.
2. Open STM32CubeIDE.
3. Import the project into the workspace.
4. Build the project.
5. Connect the required sensors and ESP8266 module according to the circuit connections.
6. Flash the firmware to the STM32F401RBT6 board.

## Future Improvements

- Complete integration of all sensors.
- Improve Wi-Fi reconnection handling.
- Implement reliable remote monitoring.
- Implement automatic irrigation based on soil moisture.
- Add remote monitoring and control features.

## Author

Embedded Systems Project – Smart Weather Monitoring System

## License

This project is currently shared for educational and learning purposes.
