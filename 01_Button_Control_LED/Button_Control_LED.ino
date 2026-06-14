#define key1_pin 14
#define key2_pin 27
#define key3_pin 26
#define key4_pin 25

#define led1_pin 15
#define led2_pin 2
#define led3_pin 0
#define led4_pin 4

typedef unsigned char u8;
typedef unsigned int u16;

u8 g_key=0;
u8 g_led1_sta=0;
u8 g_led2_sta=0;
u8 g_led3_sta=0;
u8 g_led4_sta=0;

#define KEY1_PRESS 1
#define KEY2_PRESS 2
#define KEY3_PRESS 3
#define KEY4_PRESS 4
#define KEY_UNPRESS 0

u8 key_scan(u8 mode)
{
  static u8 key=1;

  if(mode)key=1;
  if (key == 1 && (digitalRead(key1_pin) == 0 || digitalRead(key2_pin) == 0 || digitalRead(key3_pin) == 0 || digitalRead(key4_pin) == 0))
  {
    delay(10);
    key=0;
    if(digitalRead(key1_pin)==0)
      return KEY1_PRESS;
    else if(digitalRead(key2_pin)==0)
      return KEY2_PRESS;
    else if(digitalRead(key3_pin)==0)
      return KEY3_PRESS;
    else if(digitalRead(key4_pin)==0)
      return KEY4_PRESS;
  }
  else if(digitalRead(key1_pin)==1&&digitalRead(key2_pin)==1&&digitalRead(key3_pin)==1&&digitalRead(key4_pin)==1)
  {
    key=1;
  }
  return KEY_UNPRESS;
}



void setup() {
  // put your setup code here, to run once:
  pinMode(key1_pin,INPUT_PULLUP);
  pinMode(key2_pin,INPUT_PULLUP);
  pinMode(key3_pin,INPUT_PULLUP);
  pinMode(key4_pin,INPUT_PULLUP);

  pinMode(led1_pin,OUTPUT);
  pinMode(led2_pin,OUTPUT);
  pinMode(led3_pin,OUTPUT);
  pinMode(led4_pin,OUTPUT);

  digitalWrite(led1_pin,0);
  digitalWrite(led2_pin,0);
  digitalWrite(led3_pin,0);
  digitalWrite(led4_pin,0);

}

void loop() {
  // put your main code here, to run repeatedly:
  g_key=key_scan(0);
  if(g_key==KEY1_PRESS)
  {
    g_led1_sta=!g_led1_sta;
    digitalWrite(led1_pin,g_led1_sta);
  }
  else if(g_key==KEY2_PRESS)
  {
    g_led2_sta=!g_led2_sta;
    digitalWrite(led2_pin,g_led2_sta);
  }
  else if(g_key==KEY3_PRESS)
  {
    g_led3_sta=!g_led3_sta;
    digitalWrite(led3_pin,g_led3_sta);
  }
  else if(g_key==KEY4_PRESS)
  {
    g_led4_sta=!g_led4_sta;
    digitalWrite(led4_pin,g_led4_sta);
  }


}
