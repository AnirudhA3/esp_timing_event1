#include <Arduino.h>

// Define structure for LED control
struct LedControl {
  int ledPin;              // LED pin
  int switchPin;           // Button pin
  bool ledOn;              // LED state
  int Count;          // Count button clicks
  bool lastButtonState;    // Store last state for edge detection
  unsigned long lastUpdate; // Non-blocking loop
  int interval;            // Loop interval
};

LedControl ledCtrl = {
  .ledPin = 2,             // Onboard LED
  .switchPin = 13,         // Example switch pin
  .ledOn = false,
  .Count = 0,
  .lastButtonState = HIGH, // Button not pressed initially
  .lastUpdate = 0,
  .interval = 20
};

void setup() {
  pinMode(ledCtrl.switchPin, INPUT); // Active LOW
  pinMode(ledCtrl.ledPin, OUTPUT);

  Serial.begin(115200);
}

void loop() {
  unsigned long now = millis();
  
  // Run at defined interval (non-blocking)
  if (now - ledCtrl.lastUpdate >= ledCtrl.interval) {
    ledCtrl.lastUpdate = now;

    int switchState = digitalRead(ledCtrl.switchPin);

    // Detect rising edge = button released (HIGH after LOW)
    if (ledCtrl.lastButtonState == LOW && switchState == HIGH) {
      ledCtrl.Count++;

      // LED ON after 3 clicks
      if (!ledCtrl.ledOn && ledCtrl.Count == 3) {
        ledCtrl.ledOn = true;
        ledCtrl.Count = 0; // reset counter
        digitalWrite(ledCtrl.ledPin, HIGH);
        Serial.println("LED ON after 3 clicks");
      }
      // LED OFF after 1 click
      else if (ledCtrl.ledOn && ledCtrl.Count == 1) {
        ledCtrl.ledOn = false;
        ledCtrl.Count = 0; // reset counter
        digitalWrite(ledCtrl.ledPin, LOW);
        Serial.println("LED OFF after 1 click");
      }
    }

    ledCtrl.lastButtonState = switchState; // update state

 

  }
}
