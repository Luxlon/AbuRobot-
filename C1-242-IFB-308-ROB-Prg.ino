#include <Servo.h>

#define enA 5
#define enB 5
#define in1 3
#define in2 4
#define in3 6
#define in4 7

#define trigPin A0
#define echoPin A1
#define ledPin 2

Servo motor_servo_1;
Servo motor_servo_2;
Servo motor_servo_3;
Servo motor_servo_4;
Servo motor_servo_5;

int servo1_pos = 80;
int servo2_pos = 180;
int servo3_pos = 0;
int servo4_pos = 0;
int servo5_pos = 100;

int bt_data;
bool stopAllMovement = false;

long duration;
int distance;
int motorSpeed = 150;

// === Variabel tambahan untuk LED non-blocking ===
unsigned long previousMillis = 0;
int blinkCount = 0;
bool blinking = false;
bool ledState = false;

void setup() {
  Serial.begin(9600);

  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  motor_servo_1.attach(9);
  motor_servo_2.attach(10);
  motor_servo_3.attach(11);
  motor_servo_4.attach(12);
  motor_servo_5.attach(13);

  motor_servo_1.write(servo1_pos);
  motor_servo_2.write(servo2_pos);
  motor_servo_3.write(servo3_pos);
  motor_servo_4.write(servo4_pos);
  motor_servo_5.write(servo5_pos);

  stop_dc();
  Serial.println("Robot siap.");
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Baca data Bluetooth
  if (Serial.available() > 0) {
    bt_data = Serial.read();

    if (bt_data == 5) stopAllMovement = true;
    else stopAllMovement = false;

    if (bt_data > 20 && bt_data <= 255) {
      motorSpeed = bt_data;
      Serial.print("Kecepatan: ");
      Serial.println(motorSpeed);
    }
  }

  // === Jika Jarak Dekat ===
  if (distance < 20) {
    // Mulai kedip 3x jika belum kedip
    if (!blinking) {
      blinking = true;
      blinkCount = 0;
      previousMillis = millis();
      ledState = false;
      digitalWrite(ledPin, ledState);
    }

    // Proses LED berkedip non-blocking
    if (blinking && blinkCount < 6) {
      if (millis() - previousMillis >= 200) {
        previousMillis = millis();
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
        blinkCount++;
      }
    }

    // Hanya boleh mundur/belok
    if (stopAllMovement) stop_dc();
    else {
      if (bt_data == 2) turnLeft_dc();
      else if (bt_data == 3) backward_dc();
      else if (bt_data == 4) turnRight_dc();
      else stop_dc();
    }

  } else {
    // Jarak aman
    digitalWrite(ledPin, LOW);
    blinking = false;
    blinkCount = 0;

    if (stopAllMovement) stop_dc();
    else {
      if (bt_data == 1) forward_dc();
      else if (bt_data == 2) turnLeft_dc();
      else if (bt_data == 3) backward_dc();
      else if (bt_data == 4) turnRight_dc();
    }
  }

  // Kontrol Servo
  if (bt_data == 8 && servo1_pos < 180) motor_servo_1.write(++servo1_pos);
  else if (bt_data == 9 && servo1_pos > 0) motor_servo_1.write(--servo1_pos);
  else if (bt_data == 10 && servo2_pos > 0) motor_servo_2.write(--servo2_pos);
  else if (bt_data == 11 && servo2_pos < 180) motor_servo_2.write(++servo2_pos);
  else if (bt_data == 12 && servo3_pos > 0) motor_servo_3.write(--servo3_pos);
  else if (bt_data == 13 && servo3_pos < 180) motor_servo_3.write(++servo3_pos);
  else if (bt_data == 14 && servo4_pos < 180) motor_servo_4.write(++servo4_pos);
  else if (bt_data == 15 && servo4_pos > 0) motor_servo_4.write(--servo4_pos);
  else if (bt_data == 16 && servo5_pos > 90) motor_servo_5.write(--servo5_pos);
  else if (bt_data == 17 && servo5_pos < 150) motor_servo_5.write(++servo5_pos);

  delay(30);
}

// === Fungsi Motor DC ===
void setMotorSpeed() {
  analogWrite(enA, motorSpeed);
  digitalWrite(enB, motorSpeed > 0 ? HIGH : LOW);
}

void forward_dc() {
  setMotorSpeed();
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void backward_dc() {
  setMotorSpeed();
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void turnRight_dc() {
  setMotorSpeed();
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void turnLeft_dc() {
  setMotorSpeed();
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void stop_dc() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
  digitalWrite(enA, LOW); digitalWrite(enB, LOW);
}
