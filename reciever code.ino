#include <SPI.h>
#include <RF24.h>

RF24 radio(8, 7); // CE, CSN
const byte address[6] = "00001";

// Motor pins
int in1 = 5;
int in2 = 6;
int in3 = 9;
int in4 = 10;

struct ControlData {
  char command;
  uint8_t speed;
};

void setup() {
  Serial.begin(9600);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    ControlData data;
    radio.read(&data, sizeof(data));
    Serial.print("Received: ");
    Serial.print(data.command);
    Serial.print(" | Speed: ");
    Serial.println(data.speed);

    switch (data.command) {
      case 'F': moveForward(data.speed); break;
      case 'B': moveBackward(data.speed); break;
      case 'L': turnLeft(data.speed); break;
      case 'R': turnRight(data.speed); break;
      default:  stopMotors(); break;
    }
  }
}

void moveForward(int speed) {
  analogWrite(in1, speed); digitalWrite(in2, LOW);
  analogWrite(in3, speed); digitalWrite(in4, LOW);
}

void moveBackward(int speed) {
  digitalWrite(in1, LOW); analogWrite(in2, speed);
  digitalWrite(in3, LOW); analogWrite(in4, speed);
}

void turnLeft(int speed) {
  digitalWrite(in1, LOW); analogWrite(in2, speed);
  analogWrite(in3, speed); digitalWrite(in4, LOW);
}

void turnRight(int speed) {
  analogWrite(in1, speed); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); analogWrite(in4, speed);
}

void stopMotors() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}