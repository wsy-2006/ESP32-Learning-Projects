
#include <afstandssensor.h>

AfstandsSensor afstandssensor(4, 2);

void setup() {
  Serial.begin(115200);
}

void loop() {

  Serial.printf("测量距离：%.2f cm\r\n", afstandssensor.afstandCM());
  delay(500);
}