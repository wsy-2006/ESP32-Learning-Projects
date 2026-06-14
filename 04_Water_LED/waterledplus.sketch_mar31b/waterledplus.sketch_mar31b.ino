#define LED1 15

const char ledpin[8] = {15, 2, 0, 4, 16, 17, 5, 18};

// 定义LED编号对应的索引映射
// 这样代码更易读：你想要LED1,LED3,LED5,LED7,LED2,LED4,LED6,LED8
const int sequence[8] = {0, 2, 4, 6, 1, 3, 5, 7};  // 索引顺序

void setup() {
  for(int i = 0; i < 8; i++) {
    pinMode(ledpin[i], OUTPUT);
    digitalWrite(ledpin[i], LOW);
  }
}

void loop() {
  // 流水灯效果：按顺序依次点亮
  for(int i = 0; i < 8; i++) {
    digitalWrite(ledpin[sequence[i]], HIGH);
    delay(200);
  }
  
  // 按相同顺序依次熄灭
  for(int i = 0; i < 8; i++) {
    digitalWrite(ledpin[sequence[i]], LOW);
    delay(200);
  }
}