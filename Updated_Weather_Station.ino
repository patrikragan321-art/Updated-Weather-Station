#include <Wire.h>
#include <LiquidCrystal_I2C.h>

bool windMode = true;

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Microphone pin
const int micPin = A0;

//Light sensor pin
int lightPin = 1;

void setup() {
  pinMode(1, INPUT);

  // Start LCD
  lcd.init();
  lcd.backlight();

  // Welcome message
  lcd.setCursor(0, 0);
  lcd.print("Weather Station");

  delay(2000);
  lcd.clear();
}

void loop() {
  if (millis() % 7000 <= 100) {
    windMode = !windMode;
    lcd.clear();
  }
  int signalMax = 0;
  int signalMin = 1023;
  int lightLevel = analogRead(lightPin);

  // Measure sound for 50ms
  unsigned long startMillis = millis();

  while (millis() - startMillis < 50) {

    int sample = analogRead(micPin);

    if (sample > signalMax) {
      signalMax = sample;
    }

    if (sample < signalMin) {
      signalMin = sample;
    }
  }


  // Calculate loudness
  int loudness = signalMax - signalMin;

  if (windMode == true) {
    // Display on LCD
    lcd.setCursor(0, 0);
    lcd.print("Windiness:");

    lcd.setCursor(0, 1);
    lcd.print(loudness);

    // Clears old digits
    lcd.print("     ");

    delay(50);
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Light Intensity:");

    lcd.setCursor(0, 1);
    lcd.print(lightLevel);

    // Clears old digits
    lcd.print("     ");

    delay(50);
  }
}