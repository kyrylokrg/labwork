#include <Servo.h>

const int SERIAL_BAUD_RATE = 9600;
const int SERVO_PIN = 10;
const int FIRST_INPUT_PIN = 2;
const int INPUT_PIN_COUNT = 8;
const int ACTIVE_STATE = HIGH;
const int FIRST_INDEX = 0;
const int INVALID_POSITION = -1;
const int MIN_POSITION = 0;
const int MAX_POSITION = 7;
const int MIN_SERVO_ANGLE = 0;
const int MAX_SERVO_ANGLE = 180;
const int LOOP_DELAY_MS = 50;

Servo servo;

void configureInputPins() {
  for (int i = FIRST_INDEX; i < INPUT_PIN_COUNT; i++) {
    pinMode(FIRST_INPUT_PIN + i, INPUT);
  }
}

int readDemuxPosition() {
  for (int i = FIRST_INDEX; i < INPUT_PIN_COUNT; i++) {
    if (digitalRead(FIRST_INPUT_PIN + i) == ACTIVE_STATE) {
      return i;
    }
  }
  return INVALID_POSITION;
}

bool isValidPosition(int position) {
  return position >= MIN_POSITION && position <= MAX_POSITION;
}

int positionToAngle(int position) {
  return map(position, MIN_POSITION, MAX_POSITION, MIN_SERVO_ANGLE, MAX_SERVO_ANGLE);
}

void setServoPosition(int position) {
  if (!isValidPosition(position)) {
    return;
  }
  int angle = positionToAngle(position);
  servo.write(angle);
}

void printPosition(int position) {
  Serial.println(position);
}

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  configureInputPins();
  servo.attach(SERVO_PIN);
}

void loop() {
  int position = readDemuxPosition();
  if (isValidPosition(position)) {
    printPosition(position);
    setServoPosition(position);
  }
  delay(LOOP_DELAY_MS);
}
