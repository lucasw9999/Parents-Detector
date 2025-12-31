#include <Arduino.h>

const int PIR_PIN  = 27;
const int LED_PIN  = 18;
const int BUZZ_PIN = 17;
const int BTN_PIN  = 26;   // Button: IO26 -> button -> GND

const unsigned long HOLD_MS = 5000;

// -------------------- Modes --------------------
enum BuzzMode { MODE_SHORT = 0, MODE_LONG = 1, MODE_XMAS = 2, MODE_SILENT = 3 };
int mode = MODE_SHORT;

const char* modeName() {
  switch (mode) {
    case MODE_SHORT:  return "SHORT";
    case MODE_LONG:   return "LONG (1s)";
    case MODE_XMAS:   return "XMAS";
    case MODE_SILENT: return "SILENT";
    default:          return "?";
  }
}

// -------------------- State --------------------
unsigned long lastMotionMs = 0;
bool sessionActive = false;
bool buzzedThisSession = false;

// -------------------- Button debounce (non-blocking) --------------------
const unsigned long DEBOUNCE_MS = 80;
int lastBtnRead = HIGH;
int stableBtn   = HIGH;
unsigned long lastBtnChangeMs = 0;

// -------------------- Non-blocking sound player --------------------
// We represent a sound as steps: ON ms, OFF ms, ON ms, OFF ms, ...
struct Step { uint16_t ms; bool on; };

const Step PATTERN_SHORT[] = {
  {10, true}, {40, false}
};

const Step PATTERN_LONG[] = {
  {1000, true}, {80, false}
};

// “Merry Xmas” rhythm (Jingle-ish), rhythm only (active buzzer)
const Step PATTERN_XMAS[] = {
  // DOT=90, DASH=180, GAP=60, BAR=220
  {90,true},{60,false},{90,true},{60,false},{180,true},{60,false},
  {90,true},{60,false},{90,true},{60,false},{180,true},{220,false},

  {90,true},{60,false},{90,true},{60,false},{90,true},{60,false},{90,true},{60,false},
  {90,true},{60,false},{180,true},{220,false},

  {90,true},{60,false},{90,true},{60,false},{180,true},{250,false},
};

const Step* currentPattern = nullptr;
size_t currentLen = 0;
size_t stepIdx = 0;
bool playing = false;
unsigned long stepUntilMs = 0;

void buzzOn()  { digitalWrite(BUZZ_PIN, HIGH); }
void buzzOff() { digitalWrite(BUZZ_PIN, LOW);  }

void stopSound() {
  playing = false;
  currentPattern = nullptr;
  currentLen = 0;
  stepIdx = 0;
  buzzOff();
}

void startPatternForMode(int m) {
  stopSound();

  if (m == MODE_SILENT) return;

  if (m == MODE_SHORT) {
    currentPattern = PATTERN_SHORT;
    currentLen = sizeof(PATTERN_SHORT) / sizeof(PATTERN_SHORT[0]);
  } else if (m == MODE_LONG) {
    currentPattern = PATTERN_LONG;
    currentLen = sizeof(PATTERN_LONG) / sizeof(PATTERN_LONG[0]);
  } else { // MODE_XMAS
    currentPattern = PATTERN_XMAS;
    currentLen = sizeof(PATTERN_XMAS) / sizeof(PATTERN_XMAS[0]);
  }

  playing = true;
  stepIdx = 0;
  // start first step immediately
  if (currentPattern[0].on) buzzOn(); else buzzOff();
  stepUntilMs = millis() + currentPattern[0].ms;
}

void updateSoundPlayer() {
  if (!playing || !currentPattern) return;

  unsigned long now = millis();
  if (now < stepUntilMs) return;

  stepIdx++;
  if (stepIdx >= currentLen) {
    stopSound();
    return;
  }

  if (currentPattern[stepIdx].on) buzzOn(); else buzzOff();
  stepUntilMs = now + currentPattern[stepIdx].ms;
}

// -------------------- Setup/loop --------------------
void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZ_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);

  digitalWrite(LED_PIN, LOW);
  buzzOff();

  Serial.println("✅ PIR + LED + buzzer + mode button (non-blocking)");
  Serial.print("Current mode: "); Serial.println(modeName());
  Serial.println("Button cycles: SHORT -> LONG -> XMAS -> SILENT -> ...");
}

void handleButton() {
  int raw = digitalRead(BTN_PIN);

  // debounce
  if (raw != lastBtnRead) {
    lastBtnRead = raw;
    lastBtnChangeMs = millis();
  }

  if (millis() - lastBtnChangeMs >= DEBOUNCE_MS) {
    if (stableBtn != raw) {
      stableBtn = raw;

      // detect press (HIGH->LOW)
      if (stableBtn == LOW) {
        mode = (mode + 1) % 4;
        Serial.print("🔘 Mode changed to: ");
        Serial.println(modeName());

        // IMPORTANT: allow mode changes during playback:
        // stop current sound immediately
        stopSound();

        // optional tiny confirmation tick (skip if silent)
        if (mode != MODE_SILENT) {
          // quick non-blocking tick = just start short pattern
          startPatternForMode(MODE_SHORT);
          // but don't steal the user's chosen mode for motion; this just plays a tick
          // we'll stop it quickly so it stays a tick:
          // (leave it, it's short; or uncomment next line to stop instantly)
          // stopSound();
        }
      }
    }
  }
}

void loop() {
  handleButton();
  updateSoundPlayer();

  int pir = digitalRead(PIR_PIN);

  if (pir == HIGH) {
    lastMotionMs = millis();
  }

  // Start session only when idle
  if (!sessionActive && pir == HIGH) {
    sessionActive = true;
    buzzedThisSession = false;

    digitalWrite(LED_PIN, HIGH);
    Serial.println("👀 Session start: LED ON");

    if (!buzzedThisSession) {
      // start the chosen mode sound (non-blocking)
      startPatternForMode(mode);
      buzzedThisSession = true;

      Serial.print("🔔 Sound started (mode): ");
      Serial.println(modeName());
    }
  }

  // End session after HOLD_MS with no motion
  if (sessionActive && (millis() - lastMotionMs >= HOLD_MS)) {
    digitalWrite(LED_PIN, LOW);
    // Don't force-stop sound here; but you can if you want:
    // stopSound();
    sessionActive = false;
    buzzedThisSession = false;
    Serial.println("… No motion: LED OFF (re-armed)");
  }

  delay(5); // small loop delay, still responsive
}
