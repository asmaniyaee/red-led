#include <Keypad.h>

// LED pin
const int ledPin = 13;

// Keypad configuration
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

int number = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.begin(9600);

  Serial.println("Enter a number:");
}

void loop() {

  char key = keypad.getKey();

  if (key) {

   // Clear number
    if (key == '*') {
      number = 0;
      Serial.println("Cleared!");
  }

    // Confirm number
    else if (key == '#') {

    Serial.print("Blink count: ");
    Serial.println(number);

   for (int i = 0; i < number; i++) {

    digitalWrite(ledPin, HIGH);
    delay(500);

    digitalWrite(ledPin, LOW);
    delay(500);

  }

     number = 0;

      Serial.println("Enter a new number:");
     }

    // Read numeric keys
     else if (key >= '0' && key <= '9') {

     if (number <= 999) {
       number = number * 10 + (key - '0');
     }

      Serial.print("Number: ");
      Serial.println(number);
    }
  }
}
