#define beep_pin 25

// 定义音阶频率（单位：Hz）
#define NOTE_C4  262  // Do
#define NOTE_D4  294  // Re
#define NOTE_E4  330  // Mi
#define NOTE_F4  349  // Fa
#define NOTE_G4  392  // So
#define NOTE_A4  440  // La
#define NOTE_B4  494  // Si
#define NOTE_C5  523  // 高音Do

// 播放指定频率的声音
void play_tone(int frequency, int duration_ms) {
  if (frequency == 0) {
    delay(duration_ms);  // 休止符
    return;
  }
  
  int period = 1000000 / frequency;     // 周期（微秒）
  int half_period = period / 2;         // 半周期
  long cycles = duration_ms * 1000L / period;  // 需要多少个周期
  
  for (long i = 0; i < cycles; i++) {
    digitalWrite(beep_pin, HIGH);
    delayMicroseconds(half_period);
    digitalWrite(beep_pin, LOW);
    delayMicroseconds(half_period);
  }
}

void setup() {
  pinMode(beep_pin, OUTPUT);
}

void loop() {
  // 上行音阶：Do Re Mi Fa So La Si Do
  play_tone(NOTE_C4, 300);
  delay(50);
  play_tone(NOTE_D4, 800);
  delay(50);
  play_tone(NOTE_E4, 300);
  delay(50);
  play_tone(NOTE_F4, 800);
  delay(50);
  play_tone(NOTE_G4, 300);
  delay(50);
  play_tone(NOTE_A4, 800);
  delay(50);
  play_tone(NOTE_B4, 300);
  delay(50);
  play_tone(NOTE_C5, 800);
  delay(50);
  
  delay(1000);  // 停顿1秒
  
  // 下行音阶：Do Si La So Fa Mi Re Do
  play_tone(NOTE_C5, 300);
  delay(50);
  play_tone(NOTE_B4, 300);
  delay(50);
  play_tone(NOTE_A4, 300);
  delay(50);
  play_tone(NOTE_G4, 300);
  delay(50);
  play_tone(NOTE_F4, 300);
  delay(50);
  play_tone(NOTE_E4, 300);
  delay(50);
  play_tone(NOTE_D4, 300);
  delay(50);
  play_tone(NOTE_C4, 300);
  delay(50);
  
  delay(2000);  // 停顿2秒后重复
}