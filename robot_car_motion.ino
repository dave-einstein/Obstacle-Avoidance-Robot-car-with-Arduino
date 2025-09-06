#include <Servo.h>
Servo servo;

const int pingpin = 11;

void setup() {
  pinMode(0, OUTPUT); 
  pinMode(1, OUTPUT);
  pinMode(4, OUTPUT); 
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT); 
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT); 
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT); 
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT); 
  pinMode(13, OUTPUT);

  Serial.begin(115200);
}

long microsecondsToCentimeters(long duration) {
  return duration / 29 / 2;
}

int distancecheck() {
  pinMode(pingpin, OUTPUT);
  digitalWrite(pingpin, LOW);
  delayMicroseconds(2);
  digitalWrite(pingpin, HIGH);
  delayMicroseconds(5);
  digitalWrite(pingpin, LOW);
  pinMode(pingpin, INPUT);
  
  long duration = pulseIn(pingpin, HIGH);
  long distance = microsecondsToCentimeters(duration);
  return distance;
}

void M1_CW(int pwm) {
  digitalWrite(9, LOW);
  digitalWrite(4, HIGH);
  analogWrite(6, pwm);
  }
void M1_CCW(int pwm) {
  digitalWrite(9, HIGH);
  digitalWrite(4, LOW);
  analogWrite(6, pwm);
  }
void M1_stop() {
  digitalWrite(9, LOW);
  digitalWrite(4, LOW);
  }
void M2_CW(int pwm) {
  digitalWrite(7, HIGH);
  digitalWrite(8, LOW);
  analogWrite(5, pwm);
  }
void M2_CCW(int pwm) {
  digitalWrite(7, LOW);
  digitalWrite(8, HIGH);
  analogWrite(5, pwm);
  }
void M2_stop() {
  digitalWrite(7, LOW);
  digitalWrite(8, LOW);
  }
void M3_CW(int pwm) {
  digitalWrite(0, LOW);
  digitalWrite(1, HIGH);
  analogWrite(11, pwm);
  }
void M3_CCW(int pwm) {
  digitalWrite(0, HIGH);
  digitalWrite(1, LOW);
  analogWrite(11, pwm);
  }
void M3_stop() {
  digitalWrite(0, LOW);
  digitalWrite(1, LOW);
  }
void M4_CW(int pwm) {
  digitalWrite(12, LOW);
  digitalWrite(10, HIGH);
  analogWrite(13, pwm);
  }
void M4_CCW(int pwm) {
  digitalWrite(12, HIGH);
  digitalWrite(10, LOW);
  analogWrite(13, pwm);
  }
void M4_stop() {
  digitalWrite(12, LOW);
  digitalWrite(10, LOW);
  }
void Fwd(int pwm) {
  M1_CW(pwm);
  M2_CW(pwm);
  M3_CW(pwm);
  M4_CW(pwm);
  }
void Back(int pwm) {
  M1_CCW(pwm);
  M2_CCW(pwm);
  M3_CCW(pwm);
  M4_CCW(pwm);
}
void Left(int pwm) {
  M1_CCW(pwm);
  M2_CW(pwm);
  M3_CW(pwm);
  M4_CCW(pwm);
}
void Right(int pwm) {
  M1_CW(pwm);
  M2_CCW(pwm);
  M3_CCW(pwm);
  M4_CW(pwm);
}
void Fwd_Left(int pwm) {
  M1_stop();
  M2_CW(pwm);
  M3_CW(pwm);
  M4_stop();
}
void Back_Left(int pwm) {
  M1_stop();
  M2_CCW(pwm);
  M3_CCW(pwm);
  M4_stop();
}
void Fwd_Right(int pwm) {
  M1_CW(pwm);
  M2_stop();
  M3_stop();
  M4_CW(pwm);
}
void Back_Right(int pwm) {
  M1_CCW(pwm);
  M2_stop();
  M3_stop();
  M4_CCW(pwm);
}
void Turn_Left(int pwm) {
  M1_CCW(pwm);
  M2_CW(pwm);
  M3_CCW(pwm);
  M4_CW(pwm);
}
void Turn_Right(int pwm) {
  M1_CW(pwm);
  M2_CCW(pwm);
  M3_CW(pwm);
  M4_CCW(pwm);
}
void Stop() {
  M1_stop();
  M2_stop();
  M3_stop();
  M4_stop();
}
void Brk() {
  digitalWrite(9, HIGH);
  digitalWrite(4, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(0, HIGH);
  digitalWrite(1, HIGH);
  digitalWrite(12,HIGH);
  digitalWrite(10,HIGH);
}

void loop(){
  float distance = distancecheck();

  if(distance > 30){
    Fwd(200);   // move forward
    delay(200); // short move
  } else {
    Stop();
    delay(100);

    // Try turning right
    Fwd_Right(200);
    delay(300);
    Stop();

    distance = distancecheck(); // re-check
    if(distance <= 30){
      // Try backing right
      Back_Right(200);
      delay(300);
      Stop();

      distance = distancecheck();
      if(distance <= 30){
        // Try backing left
        Back_Left(200);
        delay(300);
        Stop();

        // If still blocked, turn around
        distance = distancecheck();
        if(distance <= 30){
          Turn_Right(200); // spin
          delay(600);
          Stop();
        }
      }
    }
  }
}
