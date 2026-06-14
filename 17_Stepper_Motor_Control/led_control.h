#ifndef _led_control_H
#define _led_control_H

#include "public.h"

#define LED1_PIN 16
#define LED2_PIN 17
#define LED3_PIN 5
#define LED4_PIN 18
#define LED5_PIN 19
#define LED6_PIN 21
#define LED7_PIN 22
#define LED8_PIN 23

void led_init(void);
void setLEDsByCount(u8 count);
void allLEDsOff(void);

#endif