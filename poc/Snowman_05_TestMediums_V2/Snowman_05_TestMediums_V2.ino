// Estimate midrange amplitude from three peak-to-peak measurements.
const unsigned long WINDOW_MS = 40;
const int GREEN_LED_PIN = 6;
// Maximum residual measured during 30 seconds of silence with V1.
const int NOISE_THRESHOLD = 88;

// Connect the serial plotter and enable only the green LED.
void setup() {
  Serial.begin(115200);
  pinMode(GREEN_LED_PIN, OUTPUT);
}

// Measure one window, update the LED and report raw then midrange amplitude.
void loop() {
  int micMin = 1023;
  int micMax = 0;
  int bassMin = 1023;
  int bassMax = 0;
  int trebleMin = 1023;
  int trebleMax = 0;

  const unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    const int mic = analogRead(A0);
    const int bass = analogRead(A1);
    const int treble = analogRead(A2);

    micMin = min(micMin, mic);
    micMax = max(micMax, mic);
    bassMin = min(bassMin, bass);
    bassMax = max(bassMax, bass);
    trebleMin = min(trebleMin, treble);
    trebleMax = max(trebleMax, treble);
  }

  // Use 32-bit operands before squaring on the Nano.
  const long rawAmplitude = micMax - micMin;
  const long lowAmplitude = bassMax - bassMin;
  const long highAmplitude = trebleMax - trebleMin;
  const long rawPower = rawAmplitude * rawAmplitude;
  const long lowPower = lowAmplitude * lowAmplitude;
  const long highPower = highAmplitude * highAmplitude;

  // The RC responses overlap, so the residual can be negative.
  const long midPower = max(0L, rawPower - lowPower - highPower);
  const int midAmplitude = (int)sqrt(midPower);
  const int brightness = midAmplitude > NOISE_THRESHOLD
      ? map(midAmplitude, 0, 1023, 0, 255)
      : 0;
  analogWrite(GREEN_LED_PIN, brightness);

  Serial.print(rawAmplitude);
  Serial.print('\t');
  Serial.println(midAmplitude);
}
