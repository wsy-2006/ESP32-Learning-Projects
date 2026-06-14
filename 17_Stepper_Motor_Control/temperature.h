#ifndef _temperature_H
#define _temperature_H

#include "public.h"

// 注意：不要在头文件中定义 ONE_WIRE_BUS 和包含库！
// 让 cpp 文件自己包含

void temp_init(void);
float temp_read(void);
u8 getMaxAllowedSpeedByTemp(float temp);
u8 getLEDCountByTemp(float temp);

#endif