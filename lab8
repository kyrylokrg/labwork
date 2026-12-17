const int DIRECTION_INPUT_PIN = 2;
const int STOP_INPUT_PIN = A0;

const int SHIFT_LATCH_PIN = 12;
const int SHIFT_CLOCK_PIN = 4;
const int SHIFT_ENABLE_PIN = 7;
const int SHIFT_DATA_PIN = 8;

const int M1_PWM_PIN = 11;
const int M2_PWM_PIN = 3;
const int M3_PWM_PIN = 6;
const int M4_PWM_PIN = 5;

const bool REVERSE_M1 = false;
const bool REVERSE_M2 = false;
const bool REVERSE_M3 = false;
const bool REVERSE_M4 = false;

const int DRIVE_SPEED = 101;
const int ZERO_SPEED = 0;
const int PWM_LIMIT = 255;

const int SIGN_STOP = 0;
const int SIGN_FORWARD = 1;
const int SIGN_BACKWARD = -1;

const unsigned long DECEL_TIME_MS = 600;
const unsigned long DECEL_INTERVAL_MS = 30;

const byte M1_FWD_BIT = 2;
const byte M1_REV_BIT = 3;
const byte M2_FWD_BIT = 1;
const byte M2_REV_BIT = 4;
const byte M3_FWD_BIT = 5;
const byte M3_REV_BIT = 7;
const byte M4_FWD_BIT = 0;
const byte M4_REV_BIT = 6;

const byte REGISTER_CLEAR = 0;
const unsigned long NO_TIMESTAMP = 0;

enum DriveCommand
{
  CMD_STOP,
  CMD_FORWARD,
  CMD_BACKWARD
};

enum MotionState
{
  STATE_MOVING,
  STATE_DECELERATING,
  STATE_IDLE
};

byte motorRegisterMask = REGISTER_CLEAR;
DriveCommand activeCommand = CMD_STOP;
DriveCommand pendingCommand = CMD_STOP;
MotionState motionState = STATE_IDLE;

int activeSpeed = ZERO_SPEED;
int decelInitialSpeed = ZERO_SPEED;
unsigned long decelStartMs = NO_TIMESTAMP;
unsigned long lastDecelStepMs = NO_TIMESTAMP;

void setupHardwarePins()
{
  pinMode(DIRECTION_INPUT_PIN, INPUT);
  pinMode(STOP_INPUT_PIN, INPUT);

  pinMode(SHIFT_LATCH_PIN, OUTPUT);
  pinMode(SHIFT_CLOCK_PIN, OUTPUT);
  pinMode(SHIFT_ENABLE_PIN, OUTPUT);
  pinMode(SHIFT_DATA_PIN, OUTPUT);

  pinMode(M1_PWM_PIN, OUTPUT);
  pinMode(M2_PWM_PIN, OUTPUT);
  pinMode(M3_PWM_PIN, OUTPUT);
  pinMode(M4_PWM_PIN, OUTPUT);

  digitalWrite(SHIFT_LATCH_PIN, LOW);
  digitalWrite(SHIFT_CLOCK_PIN, LOW);
  digitalWrite(SHIFT_DATA_PIN, LOW);
  digitalWrite(SHIFT_ENABLE_PIN, LOW);
}

void latchRegister(byte mask)
{
  digitalWrite(SHIFT_LATCH_PIN, LOW);
  shiftOut(SHIFT_DATA_PIN, SHIFT_CLOCK_PIN, MSBFIRST, mask);
  digitalWrite(SHIFT_LATCH_PIN, HIGH);
}

void updateMotorMaskBitPair(byte fwdBit, byte revBit, int sign, bool reverse)
{
  int effectiveSign = reverse ? -sign : sign;

  bitWrite(motorRegisterMask, fwdBit, LOW);
  bitWrite(motorRegisterMask, revBit, LOW);

  if (effectiveSign > SIGN_STOP)
  {
    bitWrite(motorRegisterMask, fwdBit, HIGH);
  }
  else if (effectiveSign < SIGN_STOP)
  {
    bitWrite(motorRegisterMask, revBit, HIGH);
  }
}

void updateMotorPwm(int pwmValue)
{
  if (pwmValue < ZERO_SPEED)
  {
    pwmValue = ZERO_SPEED;
  }
  if (pwmValue > PWM_LIMIT)
  {
    pwmValue = PWM_LIMIT;
  }

  activeSpeed = pwmValue;
  analogWrite(M1_PWM_PIN, pwmValue);
  analogWrite(M2_PWM_PIN, pwmValue);
  analogWrite(M3_PWM_PIN, pwmValue);
  analogWrite(M4_PWM_PIN, pwmValue);
}

int commandToSign(DriveCommand cmd)
{
  if (cmd == CMD_FORWARD)
  {
    return SIGN_FORWARD;
  }
  if (cmd == CMD_BACKWARD)
  {
    return SIGN_BACKWARD;
  }
  return SIGN_STOP;
}

void updateMotorDirections(DriveCommand cmd)
{
  int sign = commandToSign(cmd);

  updateMotorMaskBitPair(M1_FWD_BIT, M1_REV_BIT, sign, REVERSE_M1);
  updateMotorMaskBitPair(M2_FWD_BIT, M2_REV_BIT, sign, REVERSE_M2);
  updateMotorMaskBitPair(M3_FWD_BIT, M3_REV_BIT, sign, REVERSE_M3);
  updateMotorMaskBitPair(M4_FWD_BIT, M4_REV_BIT, sign, REVERSE_M4);

  latchRegister(motorRegisterMask);
}

DriveCommand readCommand()
{
  if (digitalRead(STOP_INPUT_PIN) == HIGH)
  {
    return CMD_STOP;
  }

  if (digitalRead(DIRECTION_INPUT_PIN) == HIGH)
  {
    return CMD_FORWARD;
  }

  return CMD_BACKWARD;
}

void beginDeceleration(DriveCommand nextCmd, unsigned long timestampMs)
{
  pendingCommand = nextCmd;
  motionState = STATE_DECELERATING;
  decelInitialSpeed = activeSpeed;
  decelStartMs = timestampMs;
  lastDecelStepMs = timestampMs;
}

void beginMove(DriveCommand cmd)
{
  activeCommand = cmd;
  pendingCommand = cmd;
  motionState = STATE_MOVING;
  updateMotorDirections(cmd);
  updateMotorPwm(DRIVE_SPEED);
}

void completeDeceleration()
{
  updateMotorPwm(ZERO_SPEED);

  if (pendingCommand == CMD_STOP)
  {
    activeCommand = CMD_STOP;
    updateMotorDirections(CMD_STOP);
    motionState = STATE_IDLE;
    return;
  }

  beginMove(pendingCommand);
}

void stepDeceleration(unsigned long timestampMs)
{
  if (timestampMs - lastDecelStepMs < DECEL_INTERVAL_MS)
  {
    return;
  }

  lastDecelStepMs = timestampMs;
  unsigned long elapsedMs = timestampMs - decelStartMs;

  if (elapsedMs >= DECEL_TIME_MS)
  {
    completeDeceleration();
    return;
  }

  long remainingMs = (long)(DECEL_TIME_MS - elapsedMs);
  int nextPwm = (int)((remainingMs * (long)decelInitialSpeed) / (long)DECEL_TIME_MS);
  updateMotorPwm(nextPwm);
}

void stepMotionController(unsigned long timestampMs)
{
  DriveCommand requestedCommand = readCommand();

  if (motionState == STATE_DECELERATING)
  {
    pendingCommand = requestedCommand;
    stepDeceleration(timestampMs);
    return;
  }

  if (motionState == STATE_IDLE)
  {
    if (requestedCommand != CMD_STOP)
    {
      beginMove(requestedCommand);
    }
    return;
  }

  if (requestedCommand != activeCommand)
  {
    beginDeceleration(requestedCommand, timestampMs);
  }
}

void setup()
{
  setupHardwarePins();
  updateMotorDirections(CMD_STOP);
  updateMotorPwm(ZERO_SPEED);
}

void loop()
{
  stepMotionController(millis());
}
