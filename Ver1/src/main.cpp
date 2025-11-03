// Ver1 4/Oct


#include <Arduino.h>
#include <Wire.h>
#include <Ticker.h>
#include <Adafruit_NeoPixel.h>
#include "PCF8574.h"
#include "pins.h"
#include "config.h"

// ==== PCF8574 ====
PCF8574 relays(PCF8574_OUT_ADDR, SDA_PIN, SCL_PIN);
PCF8574 inputs(PCF8574_IN_ADDR, SDA_PIN, SCL_PIN);

// ==== Buzzer ====
void BuzzerOff() { digitalWrite(BUZZER_PIN, LOW); }

Ticker buzzerOffTicker(BuzzerOff, 1000, 1, MILLIS);

// ==== WS2812 ====
Adafruit_NeoPixel pixels(NUMPIXELS, WS2812_PIN, NEO_GRB + NEO_KHZ800);

// ==== Relay mapping ====
#define RELAY_GREEN 0
#define RELAY_RED   1

// ==== Input mapping ====
#define SWITCH_PIN   7   // Switch ở Input8
#define SENSOR_COUNT 7   // Sensor ở Input0..Input6


// ==== State machine ====
enum SysState { STATE_WAIT, STATE_OK, STATE_NG };
SysState lastState = STATE_WAIT;
SysState candidateState = STATE_WAIT;
int stableCount = 0;
unsigned long lastCheck = 0;


// ==== Relay helper (đảo logic) ====
void relayOn(int ch)  { relays.digitalWrite(ch, LOW); }
void relayOff(int ch) { relays.digitalWrite(ch, HIGH); }

// ==== WS2812 helper ====
void setLED(uint8_t r, uint8_t g, uint8_t b) 
{
  pixels.clear();
  pixels.setPixelColor(0, pixels.Color(r, g, b));
  pixels.show();
}

// ==== Buzzer control ====
void startBuzzer() 
{
  digitalWrite(BUZZER_PIN, HIGH);
  buzzerOffTicker.stop();
  buzzerOffTicker.start();
}

// ==== Kiểm tra 7 sensor (active mức LOW) ====
bool checkSensorsOK(int sensors[SENSOR_COUNT]) 
{
  bool ok = true;
  for (int i = 0; i < SENSOR_COUNT; i++) 
  {
    sensors[i] = inputs.digitalRead(i);
    if (sensors[i] != LOW) 
    { // Sensor phải LOW mới OK
      ok = false;
    }
  }
  return ok;
}

// ==== Kiểm tra 2 ADC, trả về cả trạng thái 0/1 ====
bool checkAdcStatus(int &adc1, int &adc2, int &adc1_status, int &adc2_status) 
{
  adc1 = analogRead(ANALOG1);
  adc2 = analogRead(ANALOG2);

  adc1_status = (adc1 < ADC_MIN || adc1 > ADC_MAX) ? 1 : 0;
  adc2_status = (adc2 < ADC_MIN || adc2 > ADC_MAX) ? 1 : 0;

  return (adc1_status == 0 && adc2_status == 0);
}

// ==== Gửi data tổng hợp về PC (7 sensor + 2 ADC = 9 giá trị) ====
void sendData(const char* status, int sensors[SENSOR_COUNT], int adc1_status, int adc2_status) 
{
  Serial.print(status);
  Serial.print(":data=");
  for (int i = 0; i < SENSOR_COUNT; i++) 
  {
    Serial.print(sensors[i]);
    Serial.print(",");
  }
  Serial.print(adc1_status);
  Serial.print(",");
  Serial.println(adc2_status);

  //OK: data=0,0,0,0,0,0,0,0,0
  //NG: data=0,0,1,0,0,0,0,0,1
}

void setup() 
{
  Serial.begin(SERIAL_BAUD);
  Wire.begin(SDA_PIN, SCL_PIN);

  // Relay init
  relays.begin();
  for (int i = 0; i < 8; i++) 
  {
    relays.pinMode(i, OUTPUT);
    relayOff(i);
  }

  // Input init
  inputs.begin();
  for (int i = 0; i < 8; i++) 
  {
    inputs.pinMode(i, INPUT);
  }

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // WS2812
  pixels.begin();
  setLED(0, 0, 0);

  Serial.println("KC868-A8S Charger Base");
}

void loop() 
{
  buzzerOffTicker.update();

  // chỉ check mỗi CHECK_INTERVAL ms
  if (millis() - lastCheck < CHECK_INTERVAL) return;
  lastCheck = millis();

  int sensors[SENSOR_COUNT];
  int adc1 = 0, adc2 = 0;
  int adc1_status = 1, adc2_status = 1;
  int sw = inputs.digitalRead(SWITCH_PIN);

  SysState newCandidate;

  if (sw == HIGH) 
  {            // Switch=1 => WAIT
    newCandidate = STATE_WAIT;
  }
  else
  {                     // Switch=0 => Working
    bool sensorsOK = checkSensorsOK(sensors);
    bool adcOK = checkAdcStatus(adc1, adc2, adc1_status, adc2_status);

    if (sensorsOK && adcOK) newCandidate = STATE_OK;
    else newCandidate = STATE_NG;
  }

  // chống nhiễu: confirm sau khi ổn định STABLE_REQUIRED lần
  if (newCandidate == candidateState) 
  {
    stableCount++;
  }
  else
  {
    candidateState = newCandidate;
    stableCount = 1;
  }

  if (stableCount >= STABLE_REQUIRED && candidateState != lastState) 
  {
    lastState = candidateState;

    switch (lastState) 
    {
      case STATE_WAIT:
        setLED(0, 0, 255);   // Blue
        relayOff(RELAY_GREEN);
        relayOff(RELAY_RED);
        digitalWrite(BUZZER_PIN, LOW);
        buzzerOffTicker.stop();
        Serial.println("Waiting");
        break;

      case STATE_OK:
        relayOn(RELAY_GREEN);
        relayOff(RELAY_RED);
        setLED(0, 255, 0);     // xanh
        digitalWrite(BUZZER_PIN, LOW);
        buzzerOffTicker.stop();
        sendData("OK", sensors, adc1_status, adc2_status);
        break;

      case STATE_NG:
        relayOff(RELAY_GREEN);
        relayOn(RELAY_RED);
        setLED(255, 0, 0);     // đỏ
        startBuzzer();
        sendData("NG", sensors, adc1_status, adc2_status);
        break;
    }
  }
}
