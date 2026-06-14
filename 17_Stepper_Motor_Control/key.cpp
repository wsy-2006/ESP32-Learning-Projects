#include "key.h"

void key_init(void)
{
  Serial.println("     key_init: starting...");
  
  Serial.println("     key_init: setting pin 14");
  pinMode(key1_pin, INPUT_PULLUP);
  
  Serial.println("     key_init: setting pin 27");
  pinMode(key2_pin, INPUT_PULLUP);
  
  Serial.println("     key_init: setting pin 33");
  pinMode(key3_pin, INPUT_PULLUP);
  
  Serial.println("     key_init: setting pin 25");
  pinMode(key4_pin, INPUT_PULLUP);
  
  Serial.println("     key_init: all pins done");
}

u8 key_scan(u8 mode)
{
  static u8 key=1;

  if(mode) key=1;
  if(key==1 && (digitalRead(key1_pin)==0 || digitalRead(key2_pin)==0 || 
     digitalRead(key3_pin)==0 || digitalRead(key4_pin)==0))
  {
    delay(10);
    key=0;
    if(digitalRead(key1_pin)==0) return KEY1_PRESS;
    else if(digitalRead(key2_pin)==0) return KEY2_PRESS;
    else if(digitalRead(key3_pin)==0) return KEY3_PRESS;
    else if(digitalRead(key4_pin)==0) return KEY4_PRESS;  
  }
  else if(digitalRead(key1_pin)==1 && digitalRead(key2_pin)==1 && 
          digitalRead(key3_pin)==1 && digitalRead(key4_pin)==1)
  {
    key=1;      
  }
  return KEY_UNPRESS;   
}