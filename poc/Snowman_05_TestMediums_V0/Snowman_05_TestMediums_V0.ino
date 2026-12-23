// Check ADC headroom on the microphone and high-pass inputs.
const unsigned long WINDOW_MS = 40;

// Start the serial plotter connection.
void setup() {
  Serial.begin(115200);
}

// Report min, max and mean in ADC counts for A0, then A2.
void loop() {
  int micMin = 1023;
  int micMax = 0;
  int trebleMin = 1023;
  int trebleMax = 0;
  unsigned long micSum = 0;
  unsigned long trebleSum = 0;
  unsigned int samples = 0;

  const unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    const int mic = analogRead(A0);
    const int treble = analogRead(A2);

    micMin = min(micMin, mic);
    micMax = max(micMax, mic);
    micSum += mic;
    trebleMin = min(trebleMin, treble);
    trebleMax = max(trebleMax, treble);
    trebleSum += treble;
    ++samples;
  }

  Serial.print(micMin);
  Serial.print('\t');
  Serial.print(micMax);
  Serial.print('\t');
  Serial.print(micSum / (float)samples, 2);
  Serial.print('\t');
  Serial.print(trebleMin);
  Serial.print('\t');
  Serial.print(trebleMax);
  Serial.print('\t');
  Serial.println(trebleSum / (float)samples, 2);
}
