# 🌡️ Digital Thermometer with MLX90614 and BeagleBone Black

Final project for the **TPSE** course. A digital infrared thermometer built around the **MLX90614** temperature sensor and the **BeagleBone Black**, with a simple real-time terminal interface and an LED alert for new temperature peaks.

---

## 📖 Overview

This project reads temperature data from the MLX90614 sensor over I2C and displays it in a clean terminal interface. Along with the current reading, the interface keeps track of the highest and lowest temperatures measured since startup, and shows the current date and time.

Whenever the current temperature exceeds the previously recorded maximum, the firmware turns on an LED connected to a GPIO pin and updates the maximum value on screen. 💡

---

## ✨ Features

- 📅 Current **date** display
- 🕒 Current **time** display
- 🌡️ **Current temperature** reading
- 🔺 **Maximum temperature** recorded
- 🔻 **Minimum temperature** recorded
- 💡 **LED alert** when a new maximum temperature is detected
- 🖥️ Simple **terminal interface** over UART

---

## 🧰 Hardware

| Component | Description |
|-----------|-------------|
| 🧠 BeagleBone Black | Microcontroller / main board |
| 🌡️ MLX90614 | Infrared (contactless) temperature sensor |
| 💡 LED | Visual indicator for new maximum temperature |
| 🔌 Resistor | Current limiting for the LED |

---

## 🔧 Protocols and Modules Used

| Module | Purpose |
|--------|---------|
| **GPIO** | Drives the LED when a new maximum temperature is detected |
| **RTC** | Provides the current date and time |
| **INTC** | Interrupt controller, handles the system interrupts |
| **UART** | Serial communication for the terminal interface |
| **I2C** | Communication with the MLX90614 sensor |

---

## ⚙️ How It Works

1. 🚀 On startup, the firmware initializes the GPIO, RTC, INTC, UART and I2C modules.
2. 📡 The MLX90614 is read periodically through the I2C bus.
3. 🔍 The reading is compared with the stored maximum and minimum values.
4. 🔺 If the current temperature is **greater than the maximum**, the LED is turned on (GPIO) and the maximum value is updated.
5. 🔻 If the current temperature is **lower than the minimum**, the minimum value is updated.
6. 🖥️ The terminal interface is refreshed over UART with the date, time, current, maximum and minimum temperatures.

---

## 🖥️ Terminal Interface

Example of the information shown on the terminal:

```
=====================================
      🌡️  DIGITAL THERMOMETER
=====================================
 Date         : DD/MM/YYYY
 Time         : HH:MM:SS
-------------------------------------
 Current Temp : XX.X °C
 Max Temp     : XX.X °C
 Min Temp     : XX.X °C
=====================================
```

---

## 🔌 Wiring

| MLX90614 | BeagleBone Black |
|----------|------------------|
| VIN | 3.3V |
| GND | GND |
| SDA | I2C SDA pin 18|
| SCL | I2C SCL pin 17|

| LED | BeagleBone Black |
|-----|------------------|
| Anode (+, through resistor) | GPIO pin 12|
| Cathode (-) | GND |

| UART CABLE| BeagleBone Black |
|----------|------------------|
| VIN | don't connect |
| GND | pin 1 of serial debug header |
| RX | pin 5 of serial debug header|
| TX | pin 4 of serial debug header|

> 📝 PINS USED FOR I2C and Led
> I2C1_SCL: pin 17 of expansion header P9
> I2C1_SDA: pin 18 of expansion header P9
> GPIO1_28: pin 12 of expansion header P9
> UART RX: pin 4 of serial debug connector header
> UART TX: pin 5 of serial debug connector header
---

## 🚀 Getting Started

1. Connect the hardware as described in the wiring section.
2. Build and load the firmware onto the BeagleBone Black.
3. Open a serial terminal connected to the board's UART.
4. Set the actual date and hour
5. Watch the temperature data update in real time! 🎉

---

## 📚 Course

Final project developed for the **TPSE** course.

---

## 👤 Author

Developed by **Davyd J. Pinheiro** 🙋
