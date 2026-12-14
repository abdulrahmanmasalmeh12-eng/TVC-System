#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>
#include <Servo.h>

Adafruit_MPU6050 mpu;
Adafruit_BMP280 bmp;

Servo pitchServo;
Servo yawServo;

float pitchOffset = 0;
float rollOffset = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // --- IMU - MPU6050 ---
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1);
  }
  Serial.println("MPU6050 OK");

  // --- Barometer - BMP280 ---
  if (!bmp.begin(0x76)) {
    if (!bmp.begin(0x77)) {
      Serial.println("BMP280 not found!");
      while (1);
    }
  }
  Serial.println("BMP280 OK");

  // --- Servos ---
  pitchServo.attach(9);
  yawServo.attach(10);

  pitchServo.write(90);
  yawServo.write(90);

  delay(1000);

  // --- Calibration ---
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  //Way Board is facing
  pitchOffset = atan2(-a.acceleration.x,
                      sqrt(a.acceleration.y * a.acceleration.y +
                           a.acceleration.z * a.acceleration.z)) * 57.2958;

  rollOffset  = atan2(a.acceleration.y, a.acceleration.z) * 57.2958;

  Serial.println("Calibration done.");
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // ---  pitch/roll in account to our IMU orientation ---
  float pitch = atan2(-a.acceleration.x,
                      sqrt(a.acceleration.y * a.acceleration.y +
                           a.acceleration.z * a.acceleration.z)) * 57.2958 - pitchOffset;

  float roll  = atan2(a.acceleration.y, a.acceleration.z) * 57.2958 - rollOffset;

  // --- power ---
  float pitchOut = 90 + pitch * 2;   // Strong movement
  float rollOut  = 90 + roll  * 2;

  // --- max servo range ---
  pitchOut = constrain(pitchOut, 20, 160);
  rollOut  = constrain(rollOut, 20, 160);

  // --- output to servos  ---
  pitchServo.writeMicroseconds(map(pitchOut, 0, 180, 1000, 2000));
  yawServo.writeMicroseconds(map(rollOut, 0, 180, 1000, 2000));

  // --- Debug ---
  Serial.print("Pitch: ");
  Serial.print(pitch);
  Serial.print(" | Roll: ");
  Serial.print(roll);
  Serial.print(" | ServoPitch: ");
  Serial.print(pitchOut);
  Serial.print(" | ServoRoll: ");
  Serial.println(rollOut);

  delay(10);
}
