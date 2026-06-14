#include "Arduino.h"
typedef unsigned char u8;
typedef unsigned int u16;
typedef unsigned long u32;
#define led1pin 15

void led_init(void)
{
  pinMode(led1pin,OUTPUT);
}

float adcvol=0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  adcvol=3.3*(float)analogRead(34)/4095;
  Serial.print("ADC检测电压：");
  Serial.print(adcvol);
  Serial.println("V");
  delay(500);
}
