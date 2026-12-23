// Compare raw and high-pass peak-to-peak amplitudes in the same window.
const unsigned long WINDOW_MS = 40;

// Start the serial plotter connection.
void setup() {
  Serial.begin(115200);
}

// Report A0 then A2 in ADC counts, one pair per window.
void loop() {
  int micMin = 1023;
  int micMax = 0;
  int trebleMin = 1023;
  int trebleMax = 0;

  const unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    const int mic = analogRead(A0);
    const int treble = analogRead(A2);

    micMin = min(micMin, mic);
    micMax = max(micMax, mic);
    trebleMin = min(trebleMin, treble);
    trebleMax = max(trebleMax, treble);
  }

  Serial.print(micMax - micMin);
  Serial.print('\t');
  Serial.println(trebleMax - trebleMin);
}
