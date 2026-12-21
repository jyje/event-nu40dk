constexpr unsigned long kBlinkIntervalMs = 1000;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(kBlinkIntervalMs);
  digitalWrite(LED_BUILTIN, LOW);
  delay(kBlinkIntervalMs);
}
