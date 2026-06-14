/*
项目名称：智能工位在岗监测与自动温控系统
实现功能：
1. HC-SR04超声波检测人员是否入座工位
2. 有人在岗LED点亮，自动累计在岗时长
3. DS18B20采集环境温度
4. 温度超标自动开启散热小风扇，降温后自动关闭
5. 串口实时打印距离、温度、在岗状态、在岗时间
*/

//===================== 1.引脚与阈值宏定义 =====================
//超声波引脚
#define TRIG_PIN    4
#define ECHO_PIN    2
//LED在岗指示灯
#define LED_PIN     23
//小风扇控制引脚
#define FAN_PIN     25
//DS18B20温度传感器引脚
#define TEMP_PIN    26

//功能阈值自定义
#define PEOPLE_DIST 30.0f    // 小于30cm判定有人到岗
#define FAN_TEMP    30.0f    // 大于30℃开启风扇

//===================== 2.全局状态与计时变量 =====================
float nowDist = 0.0f;       // 当前检测距离
float nowTemp = 0.0f;       // 当前环境温度
bool isWork = false;        // 在岗状态标记
bool fanState = false;      // 风扇状态标记

unsigned long startTime = 0;  // 到岗起始时间
unsigned long workTime = 0;   // 累计在岗时长(秒)

//引入DS18B20必备单总线库
#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

//===================== 3.自定义功能函数 =====================
// 读取超声波距离 单位cm
float getUltrasonicDist()
{
  digitalWrite(TRIG_PIN,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN,LOW);
  
  long echoTime = pulseIn(ECHO_PIN,HIGH,30000);
  float dis = echoTime * 0.01715f;
  return dis;
}

// 读取环境温度 单位℃
float getEnvTemp()
{
  // 不打印任何调试信息，只读取温度
  tempSensor.requestTemperatures();
  float temp = tempSensor.getTempCByIndex(0);
  
  // 如果传感器异常返回默认值，避免乱码
  if(temp == -127.00) return 0.0f;
  return temp;
}

// 在岗检测 + LED控制 + 在岗计时逻辑
void dutyJudge()
{
  nowDist = getUltrasonicDist();
  
  // 检测到人员入座
  if(nowDist < PEOPLE_DIST && nowDist > 0)
  {
    if(isWork == false)
    {
      isWork = true;
      startTime = millis();  // 记录到岗时刻
    }
    digitalWrite(LED_PIN,HIGH);
    // 计算在岗时长 转为秒
    workTime = (millis() - startTime) / 1000;
  }
  // 人员离开工位
  else
  {
    isWork = false;
    digitalWrite(LED_PIN,LOW);
  }
}

// 温度检测 + 自动风扇控制
void fanAutoControl()
{
  nowTemp = getEnvTemp();
  if(nowTemp > FAN_TEMP&& nowTemp!=-127&&isWork==true)
  {
    digitalWrite(FAN_PIN,HIGH);
    fanState = true;
  }
  else
  {
    digitalWrite(FAN_PIN,LOW);
    fanState = false;
  }
}

// 串口统一数据打印
void printAllData()
{
  Serial.println("==========================");
  Serial.print("实时检测距离：");
  Serial.print(nowDist);
  Serial.println(" cm");
  
  Serial.print("环境实时温度：");
  Serial.print(nowTemp);
  Serial.println(" ℃");
  
  if(isWork)
  {
    Serial.print("在岗状态：已到岗 | 在岗时长：");
    Serial.print(workTime);
    Serial.println(" 秒");
  }
  else
  {
    Serial.println("在岗状态：无人在岗");
  }
  
  if(fanState)
    Serial.println("风扇状态：已开启散热");
  else
    Serial.println("风扇状态：关闭待机");
  Serial.println("\n");
}

//===================== 4.系统初始化 =====================
void setup()
{
  Serial.begin(115200);
  
  //引脚模式初始化
  pinMode(TRIG_PIN,OUTPUT);
  pinMode(ECHO_PIN,INPUT);
  pinMode(LED_PIN,OUTPUT);
  pinMode(FAN_PIN,OUTPUT);
  
  //初始状态关闭外设
  digitalWrite(LED_PIN,LOW);
  digitalWrite(FAN_PIN,LOW);
  
  //温度传感器初始化
  delay(2000);
  tempSensor.begin();

}

//===================== 5.主循环逻辑 =====================
void loop()
{
  dutyJudge();        // 在岗识别+LED+计时
  fanAutoControl();   // 温控风扇自动控制
  printAllData();     // 串口打印所有数据
  
  delay(3000);         // 3000ms采集一次
}