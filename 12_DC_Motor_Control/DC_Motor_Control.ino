#define motorpin 25

void setup() {
  pinMode(motorpin, OUTPUT);
  
  for(int i = 0; i < 3; i++) {  // 循环3次
    digitalWrite(motorpin, 1);
    delay(3000);
    digitalWrite(motorpin, 0);
    if(i < 2) delay(1000);  // 可选：每次循环之间的间隔（除了最后一次）
  }
}

void loop() {
  // 空循环，什么都不做
}