#include <Wire.h>
#include <SPI.h>
#include <RF24.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

RF24 radio(8, 7); // CE, CSN
const byte address[6] = "00001";

Adafruit_MPU6050 mpu;

struct ControlData {
  char command;
  uint8_t speed; // 0–255
};

void setup() {
  Serial.begin(9600);
  Wire.begin();

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1);
  }
  delay(100);
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  ControlData data;
  data.command = 'S';
  data.speed = 0;

  float ax = a.acceleration.y; // Forward/Backward
  float ay = a.acceleration.x; // Left/Right

  // Debugging
  Serial.print("X (ay): ");
  Serial.print(ay);
  Serial.print(" | Y (ax): ");
  Serial.println(ax);

  // Calculate speed based on tilt (cap to max 255)
  int speed = 0;
  float magnitude = 0;

  if (abs(ax) > abs(ay)) {
    magnitude = abs(ax);
  } else {
    magnitude = abs(ay);
  }

  speed = map(constrain((int)(magnitude * 20), 0, 255), 0, 255, 100, 255);
  data.speed = speed;

  // Determine command
  if (ax > 5.0) data.command = 'R';
  else if (ax < -5.0) data.command = 'L';
  else if (ay > 4.0) data.command = 'B';
  else if (ay < -4.0) data.command = 'F';
  else data.command = 'S';

  // Send both command + speed
  radio.write(&data, sizeof(data));
  Serial.print("Sent: ");
  Serial.print(data.command);
  Serial.print(" | Speed: ");
  Serial.println(data.speed);

  delay(100);
}