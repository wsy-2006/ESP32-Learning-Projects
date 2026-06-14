#include <OneWire.h>
#include <DallasTemperature.h>

#define ONEWIREBUS 13
#define MOTOR_PIN  15    // 电机控制引脚
#define BEEP_PIN   26    // 蜂鸣器引脚

OneWire oneWire(ONEWIREBUS);
DallasTemperature sensors(&oneWire);

bool alarmTriggered = false;

// 快速方波驱动 → 单脚蜂鸣器一定响
void beep() {

  digitalWrite(BEEP_PIN, HIGH);
  
}

// 电机旋转函数（运行一段时间后停止）
void runMotor(int duration) {
  digitalWrite(MOTOR_PIN, HIGH);   // 电机启动
  delay(duration);                 // 运行duration毫秒
  digitalWrite(MOTOR_PIN, LOW);    // 电机停止
}

void setup() {
  Serial.begin(115200);
  sensors.begin();

  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(BEEP_PIN, OUTPUT);

  digitalWrite(MOTOR_PIN, LOW);    // 确保电机初始状态为关闭
  digitalWrite(BEEP_PIN, LOW);
}

void loop() {
  sensors.requestTemperatures();
  float tempc = sensors.getTempCByIndex(0);

  Serial.print("当前温度：");
  Serial.print(tempc);
  Serial.println(" ℃");

  if (tempc > 26.5 && tempc != DEVICE_DISCONNECTED_C) {
    if (!alarmTriggered) {
      Serial.println("温度超温报警！");
      digitalWrite(MOTOR_PIN, HIGH);   // 电机启动并保持
      beep();
      alarmTriggered = true;
    }
  } else {
    if (alarmTriggered) {
      digitalWrite(MOTOR_PIN, LOW);    // 温度正常，电机关闭
      alarmTriggered = false;
    }
  }

  delay(1000);
}