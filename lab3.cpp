const int BTN_RESET = 2;
const int SENSOR_PIN = 3;
const int RESET_OUT = 4;
const int Q_PIN = 5;
const int Q_BAR_PIN = 6;
const int LED_FORBIDDEN = 7;

const long BAUD_RATE = 9600;
const unsigned long PLOT_DELAY = 50;

void configurePins() {
  pinMode(BTN_RESET, INPUT_PULLUP);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(RESET_OUT, OUTPUT);
  pinMode(Q_PIN, INPUT);
  pinMode(Q_BAR_PIN, INPUT);
  pinMode(LED_FORBIDDEN, OUTPUT);
}

bool isResetPressed() {
  return digitalRead(BTN_RESET) == LOW;
}

bool isCollision() {
  return digitalRead(SENSOR_PIN) == LOW;
}

void setResetOut(bool active) {
  digitalWrite(RESET_OUT, active ? HIGH : LOW);
}

bool isForbidden(int q, int qBar) {
  return q == LOW && qBar == LOW;
}

void setForbiddenLed(bool active) {
  digitalWrite(LED_FORBIDDEN, active ? HIGH : LOW);
}

void printSignal(const char* name, int value, bool isLast) {
  Serial.print(name);
  Serial.print(":");
  Serial.print(value);
  if (isLast) {
    Serial.println();
  } else {
    Serial.print("\t");
  }
}

void sendPlotter(int q, int qBar, bool reset, bool collision, bool forbidden) {
  printSignal("Q", q, false);
  printSignal("Q_bar", qBar, false);
  printSignal("Reset", reset, false);
  printSignal("Collision", collision, false);
  printSignal("Forbidden", forbidden, true);
}

void setup() {
  configurePins();
  Serial.begin(BAUD_RATE);
}

void loop() {
  bool reset = isResetPressed();
  bool collision = isCollision();

  setResetOut(reset);

  int q = digitalRead(Q_PIN);
  int qBar = digitalRead(Q_BAR_PIN);
  bool forbidden = isForbidden(q, qBar);

  setForbiddenLed(forbidden);
  sendPlotter(q, qBar, reset, collision, forbidden);

  delay(PLOT_DELAY);
}
