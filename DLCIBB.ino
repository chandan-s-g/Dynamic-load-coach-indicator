#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==== LCD ====
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ==== Pins ====
const byte ENTRY_PIN = 2;
const byte EXIT_PIN  = 3;

const byte RED_LED    = 8;
const byte YELLOW_LED = 9;
const byte GREEN_LED  = 10;
const byte BUZZER     = 11;

// ==== Settings ====
const int CAPACITY = 10;
const unsigned long DEBOUNCE_MS = 200;

// ==== State ====
int count = 0;
bool lastEntry = HIGH;
bool lastExit  = HIGH;
unsigned long lastEntryTime = 0;
unsigned long lastExitTime  = 0;
bool fullBeeped = false;   // prevent repeat beeps when full

void setup() {
  pinMode(ENTRY_PIN, INPUT_PULLUP);
  pinMode(EXIT_PIN,  INPUT_PULLUP);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.begin(9600);

  // LCD init
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Coach Counter");
  lcd.setCursor(0, 1);
  lcd.print("READY...");
  delay(1500);
}

void loop() {
  unsigned long now = millis();

  bool entryNow = digitalRead(ENTRY_PIN);
  bool exitNow  = digitalRead(EXIT_PIN);

  // ==== ENTRY ====
  if (lastEntry == HIGH && entryNow == LOW && (now - lastEntryTime) > DEBOUNCE_MS) {
    if (count < CAPACITY) {
      count++;
      shortBeep();   // ✅ Single short beep
      printStatus("ENTRY");
    }
    lastEntryTime = now;
  }

  // ==== EXIT ====
  if (lastExit == HIGH && exitNow == LOW && (now - lastExitTime) > DEBOUNCE_MS) {
    if (count > 0) {
      count--;
      shortBeep();   // ✅ Single short beep
      printStatus("EXIT");
    }
    lastExitTime = now;
  }

  lastEntry = entryNow;
  lastExit  = exitNow;

  // ===== LED + LCD Behavior =====
  if (count == CAPACITY) {
    // 🔴 Red LED BLINK
    bool blinkState = (millis() / 500) % 2 == 0;
    digitalWrite(RED_LED, blinkState);

    // LCD steady message
    lcd.setCursor(0, 0);
    lcd.print("Coach is FULL");
    lcd.setCursor(0, 1);
    lcd.print("Move Next Coach!");

    // Beep once when full reached
    if (!fullBeeped) {
      fullBeep();
      fullBeeped = true;
    }
  } 
  else if (count == (CAPACITY - 5)) {
    // 🟡 Yellow blink slow
    bool blinkState = (millis() / 1000) % 2 == 0;
    digitalWrite(YELLOW_LED, blinkState);

    lcd.setCursor(0, 0);
    lcd.print("Passengers: ");
    lcd.print(count);
    lcd.print("   ");
    lcd.setCursor(0, 1);
    lcd.print("5 seats empty    ");
    fullBeeped = false;
  }
  else if (count == 0) {
    // 🟢 Green blink fast (Empty coach)
    bool blinkState = (millis() / 500) % 2 == 0;
    digitalWrite(GREEN_LED, blinkState);

    lcd.setCursor(0, 0);
    lcd.print("Passengers: 0   ");
    lcd.setCursor(0, 1);
    lcd.print("Empty! Take seat");
    fullBeeped = false;
  } 
  else {
    // Normal mode: show count, LEDs off
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    fullBeeped = false;

    lcd.setCursor(0, 0);
    lcd.print("Passengers: ");
    lcd.print(count);
    lcd.print("   ");
    lcd.setCursor(0, 1);
    int available = CAPACITY - count;
    lcd.print(available);
    lcd.print("seats available");
  }

  delay(5);
}

void printStatus(const char *eventLabel) {
  Serial.print(eventLabel);
  Serial.print(" | Count = ");
  Serial.println(count);
}

// ==== Beep Patterns ====
void shortBeep() {
  // 🔔 Single short beep
  digitalWrite(BUZZER, HIGH);
  delay(150);
  digitalWrite(BUZZER, LOW);
}

void fullBeep() {
  // 🔔 Triple warning beep
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(200);
    digitalWrite(BUZZER, LOW);
    delay(200);
  }
}