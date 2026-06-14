#include "public.h"
#include "key.h"
#include "step_motor.h"
#include "led_control.h"
#include "temperature.h"

u8 g_key = 0;
u8 g_dir = 0;
u8 g_speed = 5;
u8 g_step = 0;
float g_currentTemp = 25.0;

void setup() {
  pinMode(2, OUTPUT);
  for(int i = 0; i < 3; i++) {
    digitalWrite(2, HIGH);
    delay(200);
    digitalWrite(2, LOW);
    delay(200);
  }
  
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("=================================");
  Serial.println("Step 1: Serial init OK");
  Serial.println("=================================");
  
  Serial.println("Step 2: Init keys...");
  key_init();
  Serial.println("     Keys init OK");
  
  Serial.println("Step 3: Init motor...");
  step_motor_init();
  Serial.println("     Motor init OK");
  
  Serial.println("Step 4: Init LED...");
  led_init();
  Serial.println("     LED init OK");
  
  Serial.println("Step 5: Init temp sensor...");
  temp_init();
  Serial.println("     Temp sensor init OK");
  
  Serial.println("=================================");
  Serial.println("System ready!");
  Serial.println("=================================");
}

void loop() {
  unsigned long start=millis();
  g_currentTemp = temp_read();
  
  static unsigned long lastPrint = 0;
  if(millis() - lastPrint >= 500) {
    lastPrint = millis();

    Serial.print("Temp: ");
    Serial.print(g_currentTemp);
    Serial.println(" C");
  
    u8 ledCount = getLEDCountByTemp(g_currentTemp);
    setLEDsByCount(ledCount);
    Serial.print("当前档位: ");
    Serial.println(g_speed);
  }
  g_key = key_scan(0);
  
  if(g_key == KEY1_PRESS) {
    g_dir = !g_dir;
    Serial.print("Direction: ");
    Serial.println(g_dir ? "CW" : "CCW");
  }
  else if(g_key == KEY2_PRESS) {
    u8 maxSpeed = getMaxAllowedSpeedByTemp(g_currentTemp);
    if(g_speed > maxSpeed) {
      g_speed--;
      Serial.print("Speed up, level: ");
      Serial.println(g_speed);
    } else {
      Serial.println("Cannot speed up!");
    }
  }
  else if(g_key == KEY3_PRESS) {
    if(g_speed < 5) {
      g_speed++;
      Serial.print("Speed down, level: ");
      Serial.println(g_speed);
    } else {
      Serial.println("Already slowest!");
    }
  }
  
  step_motor_28BYJ48_send_pulse(g_step, g_dir);
  g_step++;
  if(g_step >= 8) g_step = 0;

  delay(g_speed);
  
  // Serial.println(millis()-start);
}