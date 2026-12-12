const int DATA_PIN = 2;
const int CLOCK_PIN = 3;
const int LATCH_PIN = 4;

const int MATRIX_SIZE = 8;
const int FIRST_INDEX = 0;
const int CENTER_ROW_INDEX = 3;
const int CENTER_COLUMN_INDEX = 3;
const int LAST_BIT_INDEX = 7;
const int FIRST_BIT_INDEX = 0;
const byte SINGLE_BIT_MASK = 1;
const byte ACTIVE_LED_BIT = 1;
const unsigned long STEP_DELAY_MS = 150;

void pulsePin(int pin) {
  digitalWrite(pin, LOW);
  digitalWrite(pin, HIGH);
}

int extractBit(byte data, int bitIndex) {
  return (data >> bitIndex) & SINGLE_BIT_MASK;
}

void sendBit(int bitValue) {
  digitalWrite(DATA_PIN, bitValue);
  pulsePin(CLOCK_PIN);
}

void sendByte(byte data) {
  for (int bitIndex = LAST_BIT_INDEX; bitIndex >= FIRST_BIT_INDEX; bitIndex--) {
    int bitValue = extractBit(data, bitIndex);
    sendBit(bitValue);
  }
}

byte createRowMask(int rowIndex) {
  return ACTIVE_LED_BIT << rowIndex;
}

byte createColumnMask(int columnIndex) {
  return ~(ACTIVE_LED_BIT << columnIndex);
}

void displayLed(int rowIndex, int columnIndex) {
  byte rowsMask = createRowMask(rowIndex);
  byte columnsMask = createColumnMask(columnIndex);
  sendByte(columnsMask);
  sendByte(rowsMask);
  pulsePin(LATCH_PIN);
}

void runVerticalPass() {
  for (int rowIndex = FIRST_INDEX; rowIndex < MATRIX_SIZE; rowIndex++) {
    displayLed(rowIndex, CENTER_COLUMN_INDEX);
    delay(STEP_DELAY_MS);
  }
}

void runHorizontalPass() {
  for (int columnIndex = FIRST_INDEX; columnIndex < MATRIX_SIZE; columnIndex++) {
    displayLed(CENTER_ROW_INDEX, columnIndex);
    delay(STEP_DELAY_MS);
  }
}

void setupPins() {
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
}

void setup() {
  setupPins();
}

void loop() {
  runVerticalPass();
  runHorizontalPass();
}
