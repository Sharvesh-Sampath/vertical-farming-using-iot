# Vertical farming using IoT

This ESP32 project monitors temperature, humidity, soil moisture, and reservoir water level. It displays temperature, soil moisture, and pump status on a 16×2 I²C LCD. The firmware controls an irrigation relay from the sensor readings and includes a grow-light output and Arduino IoT Cloud integration. Since there nothing to change stfu

## Hardware and pin assignments

| Component | ESP32 connection |
| --- | --- |
| DHT22 temperature and humidity sensor | GPIO 13 |
| Analog soil moisture sensor | GPIO 34 |
| Analog reservoir water-level sensor | GPIO 35 |
| Pump relay control input | GPIO 26 |
| Grow-light control input | GPIO 27 |
| 16×2 I²C LCD | Board I²C SDA and SCL, address 0x27 |

The firmware uses active-high pump and grow-light outputs. Power the loads according to their ratings and use a suitable relay or driver between the ESP32 and each load. Check that the sensor outputs and I²C pull-ups are compatible with the ESP32's 3.3 V GPIO.

## Set up the firmware

1. Install the ESP32 board package in the Arduino IDE and select your board.
2. Install ArduinoIoTCloud, Arduino_ConnectionHandler, a LiquidCrystal_I2C library compatible with the sketch, and a DHT sensor library. WiFi support comes with the ESP32 board package.
3. Use code.cpp as the firmware source. When using the Arduino IDE, place it in a sketch folder as the matching .ino file so the IDE generates function declarations.
4. Configure your Wi-Fi credentials and Arduino IoT Cloud Thing and device. Use the connection and property configuration generated for your board and installed Arduino IoT Cloud library. The repository contains placeholder credentials and no generated Cloud property configuration.
5. Upload the firmware and open Serial Monitor at 115200 baud. Record soil readings in dry and wet conditions and reservoir readings at safe and low water levels. Use the observed values to set MOISTURE_THRESHOLD and WATER_LOW_THRESHOLD. The sketch compares raw analog readings.

## Check irrigation

The pump is eligible to turn on when the soil reading is below MOISTURE_THRESHOLD and the reservoir reading is above WATER_LOW_THRESHOLD. Check both conditions with the load disconnected first, then confirm the relay shuts off when the water level falls to or below its cutoff.
