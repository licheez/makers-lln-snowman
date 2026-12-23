// Standalone Olaf breadboard checks, Arduino Nano (ATmega328P).
const byte MIC_PIN = A0;
const byte LOW_PASS_PIN = A1;
const byte HIGH_PASS_PIN = A2;
const byte LED_PINS[] = {5, 6, 9};
const byte BUZZER_PIN = 10;
const byte TRIGGER_PIN = 2;
const byte ECHO_PIN = 4;
const byte MUTE_PIN = 3;

const unsigned long WINDOW_MS = 40;
const unsigned long UPDATE_MS = 500;
const unsigned long ECHO_TIMEOUT_US = 30000;
const unsigned int NOTES_HZ[] = {262, 330, 392};

char test = '0';
byte step = 0;
unsigned long lastUpdate = 0;

// Silence every output before switching tests.
void stopOutputs() {
  noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(TRIGGER_PIN, LOW);
  for (byte i = 0; i < 3; ++i) {
    digitalWrite(LED_PINS[i], LOW);
  }
}

// Display the commands at startup and when a test ends.
void showMenu() {
  Serial.println(F("1 LED RVB | 2 Buzzer | 3 Distance | 4 Micro"));
  Serial.println(F("5 Passe-bas | 6 Passe-haut | 7 Mute | 0 Arret"));
}

// Ignore line endings, including those received during a measurement.
bool commandPending() {
  while (Serial.available()) {
    const int c = Serial.peek();
    if (c != '\r' && c != '\n' && c != ' ' && c != '\t') {
      return true;
    }
    Serial.read();
  }
  return false;
}

// Start immediately. Unknown commands return to a safe idle state.
void selectTest(char command) {
  stopOutputs();
  test = (command >= '1' && command <= '7') ? command : '0';
  step = 0;
  lastUpdate = millis() - UPDATE_MS;
  if (test == '0') {
    showMenu();
  }
}

// Play one sequence of three colors or three separate notes.
void updateSequence() {
  if (step == 3) {
    selectTest('0');
    return;
  }
  if (test == '1') {
    if (step > 0) {
      digitalWrite(LED_PINS[step - 1], LOW);
    }
    digitalWrite(LED_PINS[step], HIGH);
  } else {
    tone(BUZZER_PIN, NOTES_HZ[step], 350);
  }
  ++step;
}

// Wait for an echo edge while keeping the serial stop command responsive.
bool waitForEcho(int level, unsigned long start) {
  while (digitalRead(ECHO_PIN) != level) {
    if (commandPending() || micros() - start >= ECHO_TIMEOUT_US) {
      return false;
    }
  }
  return true;
}

// Measure one HC-SR04 pulse. Never report a missing echo as zero cm.
void reportDistance() {
  if (digitalRead(ECHO_PIN) == HIGH) {
    Serial.println(F("D4 HIGH avant mesure"));
    return;
  }
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);
  const unsigned long start = micros();
  if (!waitForEcho(HIGH, start)) {
    if (!commandPending()) {
      Serial.println(F("Aucun echo"));
    }
    return;
  }
  const unsigned long rise = micros();
  if (!waitForEcho(LOW, start)) {
    if (!commandPending()) {
      Serial.println(F("Echo trop long"));
    }
    return;
  }
  const unsigned long duration = micros() - rise;
  Serial.print(duration / 58.0, 1);
  Serial.println(F(" cm"));
}

// Report unprocessed peak-to-peak ADC counts in a shared 40 ms window.
void reportSound() {
  const byte filterPin = (test == '5') ? LOW_PASS_PIN : HIGH_PASS_PIN;
  int micMin = 1023;
  int micMax = 0;
  int filterMin = 1023;
  int filterMax = 0;

  const unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    if (commandPending()) {
      return;
    }
    const int mic = analogRead(MIC_PIN);
    micMin = min(micMin, mic);
    micMax = max(micMax, mic);
    if (test != '4') {
      const int filtered = analogRead(filterPin);
      filterMin = min(filterMin, filtered);
      filterMax = max(filterMax, filtered);
    }
  }

  const int raw = micMax - micMin;
  Serial.print(F("A0="));
  Serial.print(raw);
  if (test != '4') {
    const int filtered = filterMax - filterMin;
    Serial.print(test == '5' ? F(" A1=") : F(" A2="));
    Serial.print(filtered);
    Serial.print(test == '5' ? F(" A1/A0=") : F(" A2/A0="));
    if (raw == 0) {
      Serial.print(F("N/D"));
    } else {
      Serial.print((float)filtered / raw, 3);
    }
  }
  Serial.println();
}

// Configure the test bench with all actuators off.
void setup() {
  Serial.begin(115200);
  for (byte i = 0; i < 3; ++i) {
    pinMode(LED_PINS[i], OUTPUT);
  }
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MUTE_PIN, INPUT_PULLUP);
  selectTest('0');
}

// Poll commands between updates. A new digit replaces the running test.
void loop() {
  if (commandPending()) {
    selectTest(Serial.read());
    return;
  }
  if (test == '0' || millis() - lastUpdate < UPDATE_MS) {
    return;
  }
  switch (test) {
    case '1':
    case '2':
      updateSequence();
      break;
    case '3':
      reportDistance();
      break;
    case '4':
    case '5':
    case '6':
      reportSound();
      break;
    case '7':
      Serial.println(digitalRead(MUTE_PIN) == LOW ? F("D3 LOW - mute actif") : F("D3 HIGH - mute inactif"));
      break;
  }
  lastUpdate = millis();
}
