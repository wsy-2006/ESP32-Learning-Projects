#define relay_pin 25
char g_i=0;

void setup() {
  // put your setup code here, to run once:
  pinMode(relay_pin,OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  g_i=!g_i;
  digitalWrite(relay_pin,g_i);
  delay(1000);

}
