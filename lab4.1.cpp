const int DATA_PIN = 2;
const int CLOCK_PIN = 3;
const int LATCH_PIN = 4;

const int LED_COUNT = 8;
const int FIRST_LED_INDEX = 0;
const int LED_INDEX_STEP = 1;
const int LAST_BIT_INDEX = 7;
const int FIRST_BIT_INDEX = 0;
const byte SINGLE_BIT_MASK = 1;
const byte SINGLE_LED_BIT = 1;
const byte EMPTY_PATTERN = 0;
const unsigned long STEP_DELAY_MS = 200;

struct RunningLight {
  int dataPin;
  int clockPin;
  int latchPin;
  int currentLedIndex;
  unsigned long stepDelayMs;

  RunningLight(int dataPin, int clockPin, int latchPin, unsigned long stepDelayMs)
    : dataPin(dataPin),
      clockPin(clockPin),
      latchPin(latchPin),
      currentLedIndex(FIRST_LED_INDEX),
      stepDelayMs(stepDelayMs) {}

  void pulsePin(int pin) {
    digitalWrite(pin, LOW);
    digitalWrite(pin, HIGH);
  }

  int extractBit(byte data, int bitIndex) {
    return (data >> bitIndex) & SINGLE_BIT_MASK;
  }

  void sendBit(int bitValue) {
    digitalWrite(dataPin, bitValue);
    pulsePin(clockPin);
  }

  void sendByte(byte data) {
    for (int bitIndex = LAST_BIT_INDEX; bitIndex >= FIRST_BIT_INDEX; bitIndex--) {
      int bitValue = extractBit(data, bitIndex);
      sendBit(bitValue);
    }
  }

  byte createLedPattern(int ledIndex) {
    return SINGLE_LED_BIT << ledIndex;
  }

  void displayPattern(byte pattern) {
    sendByte(pattern);
    pulsePin(latchPin);
  }

  void moveToNextLed() {
    currentLedIndex = (currentLedIndex + LED_INDEX_STEP) % LED_COUNT;
  }

  void init() {
    pinMode(dataPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
    pinMode(latchPin, OUTPUT);
    displayPattern(EMPTY_PATTERN);
  }

  void update() {
    byte pattern = createLedPattern(currentLedIndex);
    displayPattern(pattern);
    moveToNextLed();
    delay(stepDelayMs);
  }
};

RunningLight runningLight(DATA_PIN, CLOCK_PIN, LATCH_PIN, STEP_DELAY_MS);

void setup() {
  runningLight.init();
}

void loop() {
  runningLight.update();
}
