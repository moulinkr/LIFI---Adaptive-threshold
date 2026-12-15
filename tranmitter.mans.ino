const int LED_PIN = 8;
const int HALF_MS = 100;            // length of each half; same number in both codes
const char MESSAGE[] = " YOU'RE WATCHING THE TEXT TRANSMITTED THROUGH LIGHT ";

void half(bool on) {
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  delay(HALF_MS);
}

void sendBit(int b) {
  if (b) { half(false); half(true); }   // 1 = OFF then ON
  else   { half(true);  half(false); }  // 0 = ON then OFF
}

void sendChar(char c) {
  half(false); half(false);             // short rest, LED OFF
  sendBit(1);                           // start bit
  for (int i = 7; i >= 0; i--) {
    sendBit((c >> i) & 1);              // the 8 bits of the letter
  }
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  for (int i = 0; MESSAGE[i] != 0; i++) {
    sendChar(MESSAGE[i]);
  }
  digitalWrite(LED_PIN, LOW);
  delay(4000);                          // rest, then repeat the message
}
