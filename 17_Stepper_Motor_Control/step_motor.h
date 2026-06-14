#ifndef _step_motor_H
#define _step_motor_H

#include "public.h"

#define ina_pin   15
#define inb_pin   2
#define inc_pin   0
#define ind_pin   4

void step_motor_init(void);
void step_motor_28BYJ48_send_pulse(u8 step, u8 dir);

#endif