/*
 ESP32 超声波测距 + 分段LED
 距离规则：
 >30cm → 8盏
 >20cm → 6盏
 >10cm → 4盏
 ≤10cm → 2盏
 串口：1秒输出一次
*/

#define TRIG_PIN 4
#define ECHO_PIN 2


const int LED_PINS[] = {5, 18, 19, 23, 21, 22, 13, 15};
const int LED_NUM = 8;

volatile unsigned long startTime = 0;
volatile unsigned long endTime = 0;
volatile bool isMeasuring = false;
float distance = 0;
int ledOnCount = 0;

// 中断服务函数
void IRAM_ATTR echoHandler() {
  if (digitalRead(ECHO_PIN) == HIGH) {
    startTime = micros();
    isMeasuring = true;
  } else {
    if (isMeasuring) {
      endTime = micros();
      distance = (endTime - startTime) * 0.034 / 2;
      isMeasuring = false;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== ESP32 超声波测距启动 ===");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // LED初始化
  for (int i = 0; i < LED_NUM; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  // 绑定中断
  attachInterrupt(digitalPinToInterrupt(ECHO_PIN), echoHandler, CHANGE);
}

// LED更新函数
void updateLED() {
  if (distance > 30) {
    ledOnCount = 8;
  } else if (distance > 20) {
    ledOnCount = 6;
  } else if (distance > 10) {
    ledOnCount = 4;
  } else {
    ledOnCount = 2;
  }

  for (int i = 0; i < LED_NUM; i++) {
    digitalWrite(LED_PINS[i], i < ledOnCount ? HIGH : LOW);
  }
}

void loop() {
  static unsigned long lastSend = 0;

  // 1秒执行一次
  if (millis() - lastSend >= 1000) {
    lastSend = millis();

    // 发送触发信号
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    // 等待测距完成
    delay(100);

    // 更新LED
    updateLED();

    Serial.printf("测量距离：%.2f cm\r\n", distance);
  }
}