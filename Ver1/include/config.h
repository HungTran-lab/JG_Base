#ifndef CONFIG_H
#define CONFIG_H

// Serial
#define SERIAL_BAUD     115200

// Delay time
#define RELAY_DELAY_MS  200
#define LOOP_DELAY_MS   2000


#define ADC_MIN  000
#define ADC_MAX  500

#define STABLE_REQUIRED 5     // cần ổn định 5 lần
#define CHECK_INTERVAL 100    // ms, chu kỳ đọc

// Debug mode
#define DEBUG true   // đặt false nếu không muốn in Serial

#if DEBUG
  #define DBG_PRINT(x)  Serial.print(x)
  #define DBG_PRINTLN(x) Serial.println(x)
#else
  #define DBG_PRINT(x)
  #define DBG_PRINTLN(x)
#endif

#endif
