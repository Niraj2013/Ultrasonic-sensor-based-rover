char Bluetooth = 0;
#include <Servo.h>
Servo servo1;
#define trig 10
#define echo 11
long duration = 0;
float distance = 0;
float dist = 0;
float ldist = 0;
float rdist = 0;
#define LM2 2
#define LM1 3
#define RM2 4
#define RM1 5

float GetDistance() {
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  duration = pulseIn(echo, HIGH);
  distance = duration / 2 * 0.034;
  return distance;
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(LM2, OUTPUT);
  pinMode(LM1, OUTPUT);
  pinMode(RM2, OUTPUT);
  pinMode(RM1, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  servo1.attach(9);
  servo1.write(90);
}
void Forward() {

  Serial.println("inside Forward");
  digitalWrite(LM1, HIGH);
  digitalWrite(LM2, LOW);
  digitalWrite(RM1, HIGH);
  digitalWrite(RM2, LOW);
}

void Backward() {
  digitalWrite(LM1, LOW);
  digitalWrite(LM2, HIGH);
  digitalWrite(RM1, LOW);
  digitalWrite(RM2, HIGH);
}

void Left() {
  digitalWrite(LM1, HIGH);
  digitalWrite(LM2, LOW);
  digitalWrite(RM1, LOW);
  digitalWrite(RM2, HIGH);
}

void Right() {
  digitalWrite(LM2, HIGH);
  digitalWrite(LM1, LOW);
  digitalWrite(RM2, LOW);
  digitalWrite(RM1, HIGH);
}

void Stop() {
  digitalWrite(LM1, LOW);
  digitalWrite(LM2, LOW);
  digitalWrite(RM1, LOW);
  digitalWrite(RM2, LOW);
}

void loop() {

  if (Serial.available()) {
    Bluetooth = Serial.read();

    Serial.print("I recieved - ");
    Serial.println(Bluetooth);

    dist = GetDistance();
    Serial.print("Distance - ");
    Serial.println(dist);
    if (dist > 25.0) {
      if (Bluetooth == 'F') {
        Forward();
        delay(300);
        Stop();
      } else if (Bluetooth == 'B') {
        Backward();
        delay(300);
        Stop();
      } else if (Bluetooth == 'R') {
        Right();
        delay(230);
        Stop();
      } else if (Bluetooth == 'L') {
        Left();
        delay(230);
        Stop();
      } else if (Bluetooth == 'S') {
        Stop();
      }
    } else {
      Stop();
      delay(200);
      servo1.write(0);
      delay(250);
      rdist = GetDistance();
      Serial.print("rDist - ");
      Serial.println(rdist);
      delay(200);
      servo1.write(180);
      delay(250);
      ldist = GetDistance();
      Serial.print("lDist - ");
      Serial.println(ldist);
      delay(200);
      servo1.write(90);

      if (ldist < rdist) {
        Right();
        delay(230);
        Stop();
      } else if (ldist > rdist) {
        Left();
        delay(230);
        Stop();
      } else {
        Backward();
        delay(500);
        Stop();
      }
    }
  }
}