#include <Arduino.h>
#include <Wire.h>
#include "PCF8574.h"
#include <Adafruit_NeoPixel.h>
#include "pins.h"   // <-- include file định nghĩa chân

// ==== Khởi tạo đối tượng ====
PCF8574 pcf_out(PCF8574_OUT_ADDR, SDA_PIN, SCL_PIN);
PCF8574 pcf_in(PCF8574_IN_ADDR, SDA_PIN, SCL_PIN);
Adafruit_NeoPixel pixels(NUMPIXELS, WS2812_PIN, NEO_GRB + NEO_KHZ800);

void setup() 
{
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  // ==== Relay ====
  pcf_out.begin();
  for (int i = 0; i < 8; i++) {
    pcf_out.pinMode(i, OUTPUT);
    pcf_out.digitalWrite(i, LOW);
  }
  Serial.println("Relay PCF8574 OK");

  // ==== Input ====
  pcf_in.begin();
  for (int i = 0; i < 8; i++) {
    pcf_in.pinMode(i, INPUT);
  }
  Serial.println("Input PCF8574 OK");

  // ==== Buzzer ====
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // ==== WS2812 LED ====
  pixels.begin();
  pixels.clear();
  pixels.show();
  Serial.println("WS2812 + Buzzer ready");
}

void testRelay() {
  Serial.println("=== Test Relay ===");
  for (int i = 0; i < 8; i++) {
    pcf_out.digitalWrite(i, HIGH);
    Serial.printf("Relay %d ON\n", i+1);
    delay(200);
    pcf_out.digitalWrite(i, LOW);
    Serial.printf("Relay %d OFF\n", i+1);
    delay(200);
  }
}

void testInputs() {
  Serial.print("Inputs: ");
  for (int i = 0; i < 8; i++) {
    int val = pcf_in.digitalRead(i);
    // nếu muốn đảo logic: val = !val;
    Serial.printf("%d ", val);
  }
  Serial.println();
}

void testAnalog() {
  int a1 = analogRead(ANALOG1);
  int a2 = analogRead(ANALOG2);
  int a3 = analogRead(ANALOG3);
  int a4 = analogRead(ANALOG4);
  Serial.printf("Analog: A1=%d  A2=%d  A3=%d  A4=%d\n", a1, a2, a3, a4);
}

void testBuzzer() {
  Serial.println("Buzzer ON");
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Buzzer OFF");
}

void testWS2812() {
  Serial.println("WS2812 LED Test");
  pixels.clear();

  pixels.setPixelColor(0, pixels.Color(255, 0, 0));  // Red
  pixels.show();
  delay(300);

  pixels.setPixelColor(0, pixels.Color(0, 255, 0));  // Green
  pixels.show();
  delay(300);

  pixels.setPixelColor(0, pixels.Color(0, 0, 255));  // Blue
  pixels.show();
  delay(300);

  pixels.clear();
  pixels.show();
}

void loop() {
  testRelay();
  testInputs();
  testAnalog();
  testBuzzer();
  testWS2812();

  Serial.println("=== Cycle Done ===\n");
  delay(2000);
}
