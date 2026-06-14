#define LED1 15
const char ledpin[8]={15,2,0,4,16,17,5,18};
char g_i=0;

void setup() {
  // put your setup code here, to run once:
  char i=0;
  for(i=0;i<8;i++)
  {
    pinMode(ledpin[i],OUTPUT);
    digitalWrite(ledpin[i],LOW);
  }

}

void loop() {
  // put your main code here, to run repeatedly:
  for(g_i=0;g_i<8;g_i++)
  {
    digitalWrite(ledpin[g_i],HIGH);
    delay(200);
  }
  for(g_i=0;g_i<8;g_i++)
  {
    digitalWrite(ledpin[g_i],LOW);
    delay(200);
  }


}
