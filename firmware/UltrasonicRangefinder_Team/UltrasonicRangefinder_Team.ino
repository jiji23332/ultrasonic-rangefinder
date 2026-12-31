/*
 * 超声测距仪 · 团队改进版 v2.0
 * 目标板：Arduino Nano (ATmega328P)
 *
 * 与初版基线保持完全相同的接线，只改程序行为：
 *   HC-SR04  TRIG -> A2 (D16)   ECHO -> A3 (D17)
 *   TM1637   CLK  -> A4         DIO  -> A5   (库构造函数顺序为 CLK, DIO)
 *   红色 LED -> D13，低电平点亮（LED_ACTIVE_LOW=1 时；可用宏切换）
 *
 * 相对初版基线的改动：
 *   1. 用 pulseIn(..., timeout) 防止无回波时长时间阻塞；
 *   2. 只接受 3–400 cm 的有效回波；5 次采样取中位数，减少单次毛刺；
 *   3. 量程外显示 ---- 并熄灭 LED；量程内显示四舍五入后的整数厘米；
 *   4. LED 在距离 <100 cm 时点亮（按“小于 1 米灯亮”的说明）；
 *   5. 串口输出可读的 DIST_CM=xx 或 OUT_OF_RANGE，便于测试记录。
 */

#include <SevenSegmentTM1637.h>

// ===== 可按实物修改的配置 =====
#define LED_ACTIVE_LOW       1     // 本组样机为低电平点亮（5V→220Ω→阳极，阴极→D13）；高电平接法改 0
#define LED_TRIGGER_CM       100   // 严格小于该值点亮
#define MIN_DISTANCE_CM      3.0f
#define MAX_DISTANCE_CM      400.0f
#define ECHO_TIMEOUT_US      30000UL
#define SAMPLE_COUNT         5
#define SAMPLE_INTERVAL_MS   60
#define LOOP_INTERVAL_MS     200

// ===== 引脚定义（与初版基线接线一致） =====
const uint8_t TRIG_PIN = A2;
const uint8_t ECHO_PIN = A3;
const uint8_t LED_PIN  = 13;
SevenSegmentTM1637 display(A4, A5);   // 本库构造函数：第一个参数是 CLK，第二个是 DIO

void setLed(bool on) {
#if LED_ACTIVE_LOW
  digitalWrite(LED_PIN, on ? LOW : HIGH);
#else
  digitalWrite(LED_PIN, on ? HIGH : LOW);
#endif
}

float readDistanceOnce() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long echoUs = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (echoUs == 0) {
    return -1.0f;                     // 超时：没有收到有效回波
  }
  return (float)echoUs / 58.0f;
}

float readFilteredDistance() {
  float valid[SAMPLE_COUNT];
  uint8_t validCount = 0;

  for (uint8_t i = 0; i < SAMPLE_COUNT; i++) {
    float d = readDistanceOnce();
    if (d >= MIN_DISTANCE_CM && d <= MAX_DISTANCE_CM) {
      valid[validCount++] = d;
    }
    if (i + 1 < SAMPLE_COUNT) {
      delay(SAMPLE_INTERVAL_MS);      // 给前一次余波衰减的时间
    }
  }

  if (validCount == 0) {
    return -1.0f;
  }

  // 插入排序，样本最多 5 个
  for (uint8_t i = 1; i < validCount; i++) {
    float key = valid[i];
    int8_t j = (int8_t)i - 1;
    while (j >= 0 && valid[j] > key) {
      valid[j + 1] = valid[j];
      j--;
    }
    valid[j + 1] = key;
  }
  return valid[validCount / 2];
}

void showOutOfRange() {
  static const uint8_t dashes[4] = {0x40, 0x40, 0x40, 0x40};
  display.printRaw(dashes, 4, 0);
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  setLed(false);

  display.begin();
  display.setColonOn(false);
  display.setBacklight(80);

  Serial.begin(9600);
  Serial.println(F("ULTRASONIC_READY v2.0"));
}

void loop() {
  // 采样期间保留上一次读数，避免显示屏闪灭。
  float distance = readFilteredDistance();

  if (distance < MIN_DISTANCE_CM || distance > MAX_DISTANCE_CM) {
    showOutOfRange();
    setLed(false);
    Serial.println(F("OUT_OF_RANGE"));
  } else {
    int cm = (int)(distance + 0.5f);
    // 以显示出来的整数厘米统一判断，避免“显示 100 却亮灯”的歧义。
    if (cm < (int)MIN_DISTANCE_CM) {
      showOutOfRange();
      setLed(false);
      Serial.println(F("OUT_OF_RANGE"));
    } else if (cm > (int)MAX_DISTANCE_CM) {
      showOutOfRange();
      setLed(false);
      Serial.println(F("OUT_OF_RANGE"));
    } else {
      display.clear();
      display.print(cm);
      setLed(cm < LED_TRIGGER_CM);
      Serial.print(F("DIST_CM="));
      Serial.println(cm);
    }
  }

  delay(LOOP_INTERVAL_MS);
}
