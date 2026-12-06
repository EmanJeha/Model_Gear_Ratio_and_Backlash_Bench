/*
  GEAR RATIO AND BACKLASH LOGGER - MIS Project 07
  Board: Arduino Uno. Two incremental quadrature rotary encoders (A/B outputs), e.g.
    - KY-040 mechanical encoder (20 clicks per turn -> 80 counts per turn with this sketch), or
    - an optical encoder (e.g. 600 P/R -> 2400 counts per turn) for much better backlash readings.
  Wiring:
    Input-shaft encoder:   A -> D2   B -> D3   + -> 5V   GND -> GND
    Output-shaft encoder:  A -> D4   B -> D5   + -> 5V   GND -> GND
  (KY-040 boards have pull-up resistors. For open-collector optical encoders the internal pull-ups
   below are switched on; check the encoder's datasheet for its supply voltage.)
  Full quadrature decoding (x4) with interrupts, so no step is missed when turning by hand.

  Serial 115200 baud. Every 10 ms:   t_ms,count_in,count_out
  Commands: Z = set both counts to zero.
*/
volatile long cIn = 0, cOut = 0;
volatile uint8_t stIn = 0, stOut = 0;
// quadrature table: index = (old state << 2) | new state  ->  -1, 0 or +1
const int8_t QDEC[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

void isrIn() {                                   // D2 / D3 changed
  uint8_t s = (PIND >> 2) & 0x03;                // bits: D3 D2
  cIn += QDEC[(stIn << 2) | s]; stIn = s;
}
ISR(PCINT2_vect) {                               // D4 / D5 changed (pin change interrupt on port D)
  uint8_t s = (PIND >> 4) & 0x03;                // bits: D5 D4
  cOut += QDEC[(stOut << 2) | s]; stOut = s;
}

void setup() {
  Serial.begin(115200);
  for (byte p = 2; p <= 5; p++) pinMode(p, INPUT_PULLUP);
  stIn = (PIND >> 2) & 0x03; stOut = (PIND >> 4) & 0x03;
  attachInterrupt(digitalPinToInterrupt(2), isrIn, CHANGE);
  attachInterrupt(digitalPinToInterrupt(3), isrIn, CHANGE);
  PCICR |= (1 << PCIE2);                         // enable pin change interrupts for D0-D7
  PCMSK2 |= (1 << PCINT20) | (1 << PCINT21);     // only D4 and D5
  Serial.println(F("# READY gear logger: t_ms,count_in,count_out"));
}

unsigned long next = 0;
void loop() {
  if (Serial.available()) { char c = Serial.read(); if (c == 'Z') { noInterrupts(); cIn = 0; cOut = 0; interrupts(); Serial.println(F("# ZERO")); } }
  unsigned long t = millis();
  if (t >= next) {
    next = t + 10;
    noInterrupts(); long a = cIn, b = cOut; interrupts();
    Serial.print(t); Serial.print(','); Serial.print(a); Serial.print(','); Serial.println(b);
  }
}
