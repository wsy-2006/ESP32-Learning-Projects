#include "led_control.h"

const u8 ledPins[8] = {LED1_PIN, LED2_PIN, LED3_PIN, LED4_PIN, 
                       LED5_PIN, LED6_PIN, LED7_PIN, LED8_PIN};

void led_init(void) {
  for(int i = 0; i < 8; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  Serial.println("LED初始化完成");
}

void setLEDsByCount(u8 count) {
  allLEDsOff();
  if(count > 8) count = 8;
  for(int i = 0; i < count; i++) {
    digitalWrite(ledPins[i], HIGH);
  }
  Serial.print("LED数量: ");
  Serial.println(count);
}

void allLEDsOff(void) {
  for(int i = 0; i < 8; i++) {
    digitalWrite(ledPins[i], LOW);
  }
}