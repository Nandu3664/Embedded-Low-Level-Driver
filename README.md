# STM32 Low-Level Peripheral Drivers

## Overview

This repository contains custom low-level peripheral drivers developed for the **STM32 microcontroller family** using Embedded C.

The objective of this project is to understand STM32 hardware architecture and peripheral programming by developing drivers from scratch, working directly with memory-mapped peripheral registers instead of relying entirely on the STM32 HAL library.

## Supported Peripheral Drivers

### 1. GPIO (General Purpose Input/Output)
- GPIO pin initialization and configuration.
- Input and output modes.
- Pull-up and pull-down configuration.
- Output speed and output type configuration.
- GPIO pin read and write operations.
- Alternate function configuration.

### 2. UART (Universal Asynchronous Receiver/Transmitter)
- UART peripheral initialization.
- Baud rate configuration.
- Data transmission and reception.
- UART status flag handling.
- Interrupt-based communication support.

### 3. SPI (Serial Peripheral Interface)
- SPI peripheral initialization and configuration.
- Master mode configuration.
- Clock polarity (CPOL) and clock phase (CPHA).
- Clock speed configuration.
- Full-duplex data transmission and reception.
- SPI status flag handling.

### 4. I2C (Inter-Integrated Circuit)
- I2C peripheral initialization and configuration.
- I2C clock configuration.
- Start and Stop condition generation.
- Device addressing.
- Data transmission and reception.
- I2C status flag handling.

## Development Environment

| Component | Details |
|---|---|
| Microcontroller | STM32F446RE |
| Architecture | ARM Cortex-M4 |
| Programming Language | Embedded C |
| IDE | STM32CubeIDE |
| Debugger | ST-Link |
| Development Approach | Register-Level Programming |
| Documentation | STM32 Reference Manual and Datasheet |

## Concepts Covered

Through this project, I have worked with the following embedded systems concepts:

- Memory-mapped peripheral registers.
- Register-level programming.
- Bitwise operations and register manipulation.
- RCC (Reset and Clock Control).
- GPIO alternate function configuration.
- Peripheral clock configuration.
- Interrupt handling and NVIC.
- Embedded C programming.
- Modular driver development and header/source file organization.

## Repository Structure

```text
STM32_Low_Level_Drivers/
│
├── drivers/
│   ├── inc/
│   │   ├── stm32f446xx.h
│   │   ├── stm32f446xx_gpio_driver.h
│   │   ├── stm32f446xx_usart_driver.h
│   │   ├── stm32f446xx_spi_driver.h
│   │   └── stm32f446xx_i2c_driver.h
│   │
│   └── src/
│       ├── stm32f446xx_gpio_driver.c
│       ├── stm32f446xx_usart_driver.c
│       ├── stm32f446xx_spi_driver.c
│       └── stm32f446xx_i2c_driver.c
│
├── Src/
│   └── main.c
│
├── Inc/
│
└── README.md
```

*Note: The directory structure above is illustrative. Adjust it according to your actual repository.*

## Learning Objectives

The main objective of this project is to strengthen my understanding of STM32 peripherals and embedded software development by implementing low-level drivers from scratch.

It provides practical experience in:
- Understanding peripheral registers and their functionality.
- Developing reusable and modular peripheral drivers.
- Configuring and controlling hardware peripherals.
- Understanding communication protocols such as UART, SPI, and I2C.

## Future Improvements

- Add DMA-based communication support.
- Extend interrupt-driven communication features.
- Implement additional peripheral drivers.
- Improve driver testing and documentation.

## Author

**Nandkishor Dongre**

Embedded Software Engineer

