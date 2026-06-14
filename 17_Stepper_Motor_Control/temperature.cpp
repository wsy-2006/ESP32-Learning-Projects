#include "temperature.h"
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 13

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// 状态机变量
unsigned long lastRequestTime = 0;
float currentTemp = 25.0;
bool requestPending = false;
int debugCount = 0;

void temp_init(void) {
  sensors.begin();
  sensors.setWaitForConversion(false);  // 关键：不等待转换
  Serial.println("温度传感器初始化完成 (异步模式)");
}

float temp_read(void) {
  unsigned long now = millis();
  
  // 如果没有未完成的请求，且距离上次请求超过1秒，发起新请求
  if(!requestPending && (now - lastRequestTime >= 1000)) {
    sensors.requestTemperatures();
    requestPending = true;
    lastRequestTime = now;
  }
  
  // 如果有未完成的请求，检查转换是否完成
  if(requestPending && sensors.isConversionComplete()) {
    float temp = sensors.getTempCByIndex(0);
    if(temp != DEVICE_DISCONNECTED_C && temp != 85.0) {
      currentTemp = temp;
    }
    requestPending = false;
    
    // 调试输出（每10次打印一次）
    debugCount++;
    if(debugCount >= 10) {
      Serial.print("原始温度值: ");
      Serial.println(currentTemp);
      debugCount = 0;
    }
  }
  
  // 立即返回上次有效温度，不等待
  return currentTemp;
}

u8 getMaxAllowedSpeedByTemp(float temp) {
  if(temp > 29.0) return 5;
  else if(temp > 28.0) return 4;
  else if(temp > 27.0) return 2;
  else return 1;
}

u8 getLEDCountByTemp(float temp) {
  if(temp > 29.0) return 2;
  else if(temp > 28.0) return 4;
  else if(temp > 27.0) return 6;
  else return 8;
}