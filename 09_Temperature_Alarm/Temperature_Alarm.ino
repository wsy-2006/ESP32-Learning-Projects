#include <OneWire.h>
#include <DallasTemperature.h>

#define ONEWIREBUS 13
#define RELAY_PIN  25
#define BEEP_PIN   26    // 蜂鸣器只插这个脚

OneWire oneWire(ONEWIREBUS);
DallasTemperature sensors(&oneWire);

bool alarmTriggered = false;

// 快速方波驱动 → 单脚蜂鸣器一定响
void beep() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(BEEP_PIN, HIGH);
    delay(1000);
    digitalWrite(BEEP_PIN, LOW);
    delay(1000);
  }
}

void setup() {
  Serial.begin(115200);
  sensors.begin();

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BEEP_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW);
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

      // 继电器跳一下
      digitalWrite(RELAY_PIN, HIGH);
      delay(500);
      digitalWrite(RELAY_PIN, LOW);
      beep();

      alarmTriggered = true;
    }
  } else {
    alarmTriggered = false;
  }

  delay(1000);
}