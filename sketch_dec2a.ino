 #include <LiquidCrystal_I2C.h>
#include <Wire.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Adjust to your LCD address

const int buzzer = 9;

const int redLED = 2;
const int blueLED = 3;
const int greenLED = 4;
const int yellowLED = 5;

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(buzzer, OUTPUT);

  pinMode(redLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("Surprise Incoming!");
  lcd.setCursor(0, 1);
  lcd.print("Birthday Mode ON");
  delay(2000);
  lcd.clear();
}

void loop() {
  lcd.setCursor(0, 0);
  lcd.print("HBD Ishaa");
  lcd.setCursor(0, 1);
  lcd.print("Make a Wish Now!");
  
  playBirthday();
  stopAll();
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hope You Loved It!");
  lcd.setCursor(0, 1);
  lcd.print("Replay Soon");
  delay(3000);
  lcd.clear();
}

void playBirthday() {
  int melody[] = {
    262, 262, 294, 262, 349, 330,
    262, 262, 294, 262, 392, 349,
    262, 262, 523, 440, 349, 330, 294,
    466, 466, 440, 349, 392, 349
  };

  int noteDurations[] = {
    4, 4, 2, 2, 2, 1,
    4, 4, 2, 2, 2, 1,
    4, 4, 2, 2, 2, 2, 1,
    4, 4, 2, 2, 1, 1
  };

  for (int i = 0; i < 26; i++) {
    int duration = 1000 / noteDurations[i];
    tone(buzzer, melody[i], duration);

    digitalWrite(redLED, i % 2);
    digitalWrite(blueLED, (i + 1) % 2);
    digitalWrite(greenLED, i % 3 == 0);
    digitalWrite(yellowLED, i % 4 == 0);

    delay(duration * 1.3);
    noTone(buzzer);
  }
}

void stopAll() {
  noTone(buzzer);
  digitalWrite(redLED, LOW);
  digitalWrite(blueLED, LOW);
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
}