#include <SevenSegmentTM1637.h>

SevenSegmentTM1637 display(A4, A5);
volatile int chaoshengbo;

float checkdistance_A2_A3() {
  digitalWrite(A2, LOW);
  delayMicroseconds(2);
  digitalWrite(A2, HIGH);
  delayMicroseconds(10);
  digitalWrite(A2, LOW);
  float distance = pulseIn(A3, HIGH) / 58.00;
  delay(10);
  return distance;
}

void setup() {
  display.begin();
  Serial.begin(9600);
  chaoshengbo = 0;
  pinMode(A2, OUTPUT);
  pinMode(A3, INPUT);
  pinMode(13, OUTPUT);
}

void loop() {
  do {
    chaoshengbo = checkdistance_A2_A3();
    Serial.println(chaoshengbo);
    display.print(chaoshengbo);
    delay(1000);
    display.clear();
    if (chaoshengbo < 100) {
      digitalWrite(13, LOW);
    } else {
      digitalWrite(13, HIGH);
    }
  } while (true);
}
