// 8个LED引脚（和你写的完全一样）
const char ledpin[8] = {15, 2, 0, 4, 16, 17, 5, 18};

// 继电器引脚
#define relay_pin 25

// 全局变量
char g_i = 0;
char relay_state = LOW;  // 继电器状态

void setup() {
  // 初始化8个LED为输出
  for (g_i = 0; g_i < 8; g_i++) {
    pinMode(ledpin[g_i], OUTPUT);
    digitalWrite(ledpin[g_i], LOW);
  }

  // 初始化继电器
  pinMode(relay_pin, OUTPUT);
  digitalWrite(relay_pin, LOW);
}

void loop() {
  // ======================
  // 步骤1：8个灯依次亮
  // ======================
  for (g_i = 0; g_i < 8; g_i++) {
    
    // 点亮当前灯
    digitalWrite(ledpin[g_i], HIGH);

    // ==============================
    // 关键：到最后一个灯 → 继电器动作
    // ==============================
    if (g_i == 7) {  // 第8个灯（索引7）
      relay_state = !relay_state;          // 翻转继电器状态
      digitalWrite(relay_pin, relay_state); // 控制继电器
    }

    delay(1000);  // 亮灯间隔
  }

  // ======================
  // 步骤2：全部灯熄灭
  // ======================
  for (g_i = 0; g_i < 8; g_i++) {
    digitalWrite(ledpin[g_i], LOW);
  }

  delay(1000); // 短暂停顿，重新循环
}