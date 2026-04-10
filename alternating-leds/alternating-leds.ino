// Red LED + Laser controlled by a button
// Red on pin 12, Laser on pin 9, Button on pin 10

int redPin = 12;
int laserPin = 9;
int buttonPin = 10;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(laserPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {
    // Button pressed — both ON
    digitalWrite(redPin, HIGH);
    digitalWrite(laserPin, HIGH);

    // After 3 seconds, LED off (laser stays on)
    delay(3000);
    digitalWrite(redPin, LOW);

    // After 2 more seconds (5 total), laser off
    delay(2000);
    digitalWrite(laserPin, LOW);
  }
}
