#ifndef PINS_H
#define PINS_H

// ==== I2C ====
#define SDA_PIN 4
#define SCL_PIN 5

// ==== PCF8574 ====
#define PCF8574_OUT_ADDR 0x24   // Relay outputs
#define PCF8574_IN_ADDR  0x22   // Digital inputs

// ==== Analog ====
#define ANALOG1 36
#define ANALOG2 39
#define ANALOG3 34
#define ANALOG4 35

// ==== Buzzer + WS2812 ====
#define BUZZER_PIN 2
#define WS2812_PIN 12
#define NUMPIXELS 1

//-------------lINH TINH
#define DAT 14   // R=100---Out----R Pull up ( 4K7)
#define RF433MHz  16

// ==== RS485 ====
#define RXD 32
#define TXD 133

#endif
