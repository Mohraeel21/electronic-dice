const uint8_t SEG1[7] = {2, 3, 4, 5, 6, 7, 8};
const uint8_t SEG2[7] = {9, 10, 11, 12, 13, A0, A1};
const uint8_t BTN_ROLL = A2;
const uint8_t BTN_MODE = A3;

// Segment patterns a..g (bit0 = a ... bit6 = g)
const uint8_t DIGITS[7] = {
  0b0000000,  // blank
  0b0000110,  // 1
  0b1011011,  // 2
  0b1001111,  // 3
  0b1100110,  // 4
  0b1101101,  // 5
  0b1111101   // 6
};

const unsigned long DEBOUNCE_MS = 30;
const uint8_t ANIM_STEPS = 15;

bool twoDice = false;
uint8_t value1 = 1, value2 = 1;

void show(const uint8_t *pins, uint8_t digit) {
  for (uint8_t i = 0; i < 7; i++) {
    digitalWrite(pins[i], (DIGITS[digit] >> i) & 1);
  }
}

void render() {
  show(SEG1, value1);
  show(SEG2, twoDice ? value2 : 0);
}

bool pressed(uint8_t pin, bool &lastState, unsigned long &lastChange) {
  bool state = digitalRead(pin);
  bool event = false;
  if (state != lastState && millis() - lastChange > DEBOUNCE_MS) {
    lastChange = millis();
    if (state == LOW) event = true;
    lastState = state;
  }
  return event;
}

void rollDice() {
  for (uint8_t i = 0; i < ANIM_STEPS; i++) {
    value1 = random(1, 7);
    value2 = random(1, 7);
    render();
    delay(40 + i * 12);
  }
  value1 = random(1, 7);
  value2 = random(1, 7);
  render();
}

void setup() {
  for (uint8_t i = 0; i < 7; i++) {
    pinMode(SEG1[i], OUTPUT);
    pinMode(SEG2[i], OUTPUT);
  }
  pinMode(BTN_ROLL, INPUT_PULLUP);
  pinMode(BTN_MODE, INPUT_PULLUP);
  randomSeed(analogRead(A5) ^ micros());
  render();
}

void loop() {
  static bool lastRoll = HIGH, lastMode = HIGH;
  static unsigned long tRoll = 0, tMode = 0;

  if (pressed(BTN_MODE, lastMode, tMode)) {
    twoDice = !twoDice;
    render();
  }

  if (pressed(BTN_ROLL, lastRoll, tRoll)) {
    randomSeed(micros());
    rollDice();
  }
}