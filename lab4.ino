#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;
const int buttonPin = 2; // Connect Grove Button to D2

void setup() {
  pinMode(buttonPin, INPUT);
  lcd.begin(16, 2);

  lcd.setRGB(0, 255, 0); // Green backlight
  lcd.setCursor(0, 0);
  lcd.print("CMPE453-Section4");
  delay(6000);
  lcd.clear();
}

bool lastButtonState = LOW;

void loop() {
  bool buttonState = digitalRead(buttonPin);

  if (buttonState == HIGH && lastButtonState == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Welcome to Class");
    lcd.setCursor(0, 1);
    lcd.print("Button is ON");
  } else if (buttonState == LOW && lastButtonState == HIGH) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("GoodBye to Class");
    lcd.setCursor(0, 1);
    lcd.print("Button is OFF");
  }

  lastButtonState = buttonState;
}