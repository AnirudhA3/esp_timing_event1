#if 1 // Synchronus Non blocking 
#include <Arduino.h>

struct LedControl {
  int ledPin;              
  int switchPin;           
  int Count;               // Master flag (tracks clicks + LED state)
  bool lastButtonState;    
  unsigned long lastUpdate; 
  int interval;            
};

LedControl ledCtrl = {
  .ledPin = 2,             
  .switchPin = 32,         
  .Count = 0,              // 0 = OFF, 3 = ON
  .lastButtonState = HIGH, 
  .lastUpdate = 0,
  .interval = 20
};

void setup() {
  pinMode(ledCtrl.switchPin, INPUT_PULLUP);
  pinMode(ledCtrl.ledPin, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  unsigned long now = millis();

  if (now - ledCtrl.lastUpdate >= ledCtrl.interval) {
    ledCtrl.lastUpdate = now;

    int switchState = digitalRead(ledCtrl.switchPin);

    // Detect button release
    if (ledCtrl.lastButtonState == LOW && switchState == HIGH) {
      ledCtrl.Count++;

      if (ledCtrl.Count == 3) {
        digitalWrite(ledCtrl.ledPin, HIGH);
        Serial.println("LED ON after 3 clicks");
      }
      else if (ledCtrl.Count == 4) {
        digitalWrite(ledCtrl.ledPin, LOW);
        Serial.println("LED OFF after 1 click");
        ledCtrl.Count = 0; // reset to OFF state
      }
    }

    ledCtrl.lastButtonState = switchState;
  }
}
#endif
#if 0
// CODE 2
// #include <Arduino.h>

// const int BUTTON_PIN = 13;     // Active-low button
// const int LED_PIN    = 2;      // LED pin

// // Timings
// const unsigned long SCAN_INTERVAL = 20;          // ms, for button polling
// const unsigned long DOUBLE_PRESS_WINDOW = 400;   // ms, max gap between clicks for double press
// const unsigned long BLINK_INTERVAL = 300;        //ms, blink ON/OFF period

// // State machine
// enum State {
//   LED_OFF,
//   LED_ON,
//   LED_BLINKING
// };

// State currentState = LED_OFF;

// // Variables
// int lastBtn = HIGH;              // last button reading
// bool risingEdgeEvent = false;

// unsigned long lastScan = 0;
// unsigned long lastPressTime = 0;
// bool waitingForSecondPress = false;

// unsigned long lastBlinkTime = 0;
// bool ledOutput = LOW;   // actual LED output state when blinking

// void setup() {
//   pinMode(BUTTON_PIN, INPUT_PULLUP);  // active-low
//   pinMode(LED_PIN, OUTPUT);
//   digitalWrite(LED_PIN, LOW);
// }

// void loop() {
//   unsigned long now = millis();

//   // ----------- Event Detection (poll button) -----------
//   if (now - lastScan >= SCAN_INTERVAL) {
//     lastScan = now;
//     int reading = digitalRead(BUTTON_PIN);

//     if (lastBtn == LOW && reading == HIGH) {
//       risingEdgeEvent = true;  // rising edge
//     }
//     lastBtn = reading;
//   }

//   // ----------- Event Handling -----------
//   if (risingEdgeEvent) {
//     risingEdgeEvent = false; // consume event

//     if (waitingForSecondPress && (now - lastPressTime <= DOUBLE_PRESS_WINDOW)) {
//       // Double press detected → start blinking
//       currentState = LED_BLINKING;
//       waitingForSecondPress = false;
//       lastBlinkTime = now;
//       ledOutput = HIGH;
//       digitalWrite(LED_PIN, ledOutput);
//     } 
//     else {
//       // First press → may be single press
//       waitingForSecondPress = true;
//       lastPressTime = now;

//       if (currentState == LED_OFF) {
//         digitalWrite(LED_PIN, HIGH);
//         currentState = LED_ON;
//       } 
//       else if (currentState == LED_ON) {
//         digitalWrite(LED_PIN, LOW);
//         currentState = LED_OFF;
//       } 
//       else if (currentState == LED_BLINKING) {
//         // Single press while blinking → stop and turn OFF
//         digitalWrite(LED_PIN, LOW);
//         currentState = LED_OFF;
//       }
//     }
//   }

//   // ----------- Handle Blinking -----------
//   if (currentState == LED_BLINKING && (now - lastBlinkTime >= BLINK_INTERVAL)) {
//     lastBlinkTime = now;
//     ledOutput = !ledOutput;
//     digitalWrite(LED_PIN, ledOutput);
//   }

//   // ----------- Reset waitingForSecondPress if timeout -----------
//   if (waitingForSecondPress && (now - lastPressTime > DOUBLE_PRESS_WINDOW)) {
//     waitingForSecondPress = false; // too late → treat as single press already handled
//   }
// }
#endif
#if 0
// CODE 3
#include <Arduino.h>

// Structure for LED + button control
struct LedControl {
  int ledPin;              // LED pin
  int switchPin;           // Button pin
  bool flagOn;             // LED state (true = ON, false = OFF)
  unsigned long pressTime; // When button was pressed
};

LedControl ledCtrl = {
  .ledPin = 2,             
  .switchPin = 32,         
  .flagOn = false,         
  .pressTime = 0           
};

void setup() {
  pinMode(ledCtrl.switchPin, INPUT_PULLUP); // active LOW
  pinMode(ledCtrl.ledPin, OUTPUT);        // LED starts OFF
  Serial.begin(115200);
}

void loop() {
  int switchState = digitalRead(ledCtrl.switchPin);

  // Button just pressed → store time
  if (switchState == LOW && ledCtrl.pressTime == 0) {
    ledCtrl.pressTime = millis();
  }

  // Button just released → check duration
  if (switchState == HIGH && ledCtrl.pressTime > 0) {
    unsigned long duration = millis() - ledCtrl.pressTime;
    ledCtrl.pressTime = 0; // Reset press time

    if (duration > 2000) {                  // Long press → LED ON
      ledCtrl.flagOn = true;
      Serial.println("LED ON");  
    } else if (duration >= 500 && duration <= 1000) { // Short press → LED OFF
      ledCtrl.flagOn = false;
      Serial.println("LED OFF");  
    }
  }

  // Update LED state
  if (ledCtrl.flagOn) {
    digitalWrite(ledCtrl.ledPin, HIGH);

  } else {
    digitalWrite(ledCtrl.ledPin, LOW);
  }
}
#endif
