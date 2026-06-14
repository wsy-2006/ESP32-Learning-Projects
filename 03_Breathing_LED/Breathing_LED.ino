#include "Arduino.h"
typedef unsigned char u8;
typedef unsigned int u16;
typedef unsigned long u32;
#define led1_pin 15
u16 g_duty_value=0;
u8 g_fx=1;

void pwm_init(u8 pin,u8 chanel,u8 freq,u8 resolution)
{
  ledcSetup(chanel,freq,resolution);
  ledcAttachPin(pin,chanel);
}

void pwm_set_duty(u8 chanel,u16 duty)
{
  ledcWrite(chanel,duty);
}

void setup() {
  // put your setup code here, to run once:
  pinMode(led1_pin,OUTPUT);
  pwm_init(led1_pin,0,1000,10);

}

void loop() {
  // put your main code here, to run repeatedly:
  if(g_fx==1)
  {
    g_duty_value+=10;
    if(g_duty_value>1010) g_fx=0;
  }
  else
  {
    g_duty_value-=10;
    if(g_duty_value<10) g_fx=1;
  }
  pwm_set_duty(0,g_duty_value);
  delay(10);

}
