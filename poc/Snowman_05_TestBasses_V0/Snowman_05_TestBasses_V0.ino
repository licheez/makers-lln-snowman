// Compare raw and low-pass peak-to-peak amplitudes in the same window.
const unsigned long WINDOW_MS = 40;

// Start the serial plotter connection.
void setup() {
  Serial.begin(115200);
}

// Report A0 then A1 in ADC counts, one pair per window.
void loop() {
  int micMin = 1023;
  int micMax = 0;
  int bassMin = 1023;
  int bassMax = 0;

  const unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    const int mic = analogRead(A0);
    const int bass = analogRead(A1);

    micMin = min(micMin, mic);
    micMax = max(micMax, mic);
    bassMin = min(bassMin, bass);
    bassMax = max(bassMax, bass);
  }

  Serial.print(micMax - micMin);
  Serial.print('\t');
  Serial.println(bassMax - bassMin);
}
