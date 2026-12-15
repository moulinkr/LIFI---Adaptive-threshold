const int LDR_PIN = A0;
const int HALF_MS = 100;       // must match the transmitter
const int DELTA = 20;          // smallest jump that counts as the start of a letter
const bool DEBUG = false;      // true = also print the difference for each bit

const int BUF = 16;
int buf[BUF];
int idx = 0;
unsigned long lastCharTime = 0;
bool printedSomething = false;

int sample() {                 // average of 4 quick readings
  long s = 0;
  for (int i = 0; i < 4; i++) s += analogRead(LDR_PIN);
  return s / 4;
}

// wait until time 'from', then average the light until time 'to'
int averageBetween(unsigned long from, unsigned long to) {
  while ((long)(millis() - from) < 0) {}
  long sum = 0;
  long n = 0;
  while ((long)(millis() - to) < 0) { sum += analogRead(LDR_PIN); n++; }
  return n > 0 ? sum / n : analogRead(LDR_PIN);
}

void fillBuffer() {
  for (int i = 0; i < BUF; i++) { buf[i] = sample(); delay(5); }
  idx = 0;
}

void setup() {
  Serial.begin(9600);
  fillBuffer();
}

void loop() {
  buf[idx] = sample();
  idx = (idx + 1) % BUF;

  // newest 3 readings vs oldest 3 readings
  int newest = 0, oldest = 0;
  for (int k = 1; k <= 3; k++) newest += buf[(idx - k + BUF) % BUF];
  for (int k = 0; k < 3; k++)  oldest += buf[(idx + k) % BUF];
  newest /= 3;
  oldest /= 3;

  // start of a letter: the light just jumped UP
  if (newest - oldest > DELTA) {
    unsigned long td = millis();
    const unsigned long T = 2UL * HALF_MS;   // time for one whole bit
    byte c = 0;

    for (int i = 0; i < 8; i++) {
      unsigned long tk = td + (unsigned long)(i + 1) * T;   // middle of this bit
      int first  = averageBetween(tk - HALF_MS * 50UL / 100, tk - HALF_MS * 15UL / 100);
      int second = averageBetween(tk + HALF_MS * 60UL / 100, tk + HALF_MS * 95UL / 100);
      int diff = second - first;
      c = (c << 1) | (diff > 0 ? 1 : 0);
      if (DEBUG) { Serial.print(diff); Serial.print(' '); }
    }
    if (DEBUG) Serial.println();

    if (c >= 32 && c <= 126) {
      Serial.print((char)c);
      printedSomething = true;
      lastCharTime = millis();
    }

    // wait for the letter to finish, then start listening again
    unsigned long resume = td + 8UL * T + HALF_MS + HALF_MS / 2;
    while ((long)(millis() - resume) < 0) {}
    fillBuffer();
  }

  // new line after the message ends
  if (printedSomething && millis() - lastCharTime > 4000) {
    Serial.println();
    printedSomething = false;
  }

  delay(5);
}
