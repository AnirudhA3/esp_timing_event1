// CODE 1
// #include <Arduino.h>

// // Define structure for LED control
// struct LedControl {
//   int ledPin;              // LED pin
//   int switchPin;           // Button pin
//   bool ledOn;              // LED state
//   int Count;          // Count button clicks
//   bool lastButtonState;    // Store last state for edge detection
//   unsigned long lastUpdate; // Non-blocking loop
//   int interval;            // Loop interval
// };

// LedControl ledCtrl = {
//   .ledPin = 2,             // Onboard LED
//   .switchPin = 13,         // Example switch pin
//   .ledOn = false,
//   .Count = 0,
//   .lastButtonState = HIGH, // Button not pressed initially
//   .lastUpdate = 0,
//   .interval = 20
// };

// void setup() {
//   pinMode(ledCtrl.switchPin, INPUT_PULLUP); // Active LOW
//   pinMode(ledCtrl.ledPin, OUTPUT);

//   Serial.begin(115200);
// }

// void loop() {
//   unsigned long now = millis();
  
//   // Run at defined interval (non-blocking)
//   if (now - ledCtrl.lastUpdate >= ledCtrl.interval) {
//     ledCtrl.lastUpdate = now;

//     int switchState = digitalRead(ledCtrl.switchPin);

//     // Detect rising edge = button released (HIGH after LOW)
//     if (ledCtrl.lastButtonState == LOW && switchState == HIGH) {
//       ledCtrl.Count++;

//       // LED ON after 3 clicks
//       if (ledCtrl.ledOn==false && ledCtrl.Count == 3) {
//         ledCtrl.ledOn = true;
//         ledCtrl.Count = 0; // reset counter
//         digitalWrite(ledCtrl.ledPin, HIGH);
//         Serial.println("LED ON after 3 clicks");
//       }
//       // LED OFF after 1 click
//       else if (ledCtrl.ledOn && ledCtrl.Count == 1) {
//         ledCtrl.ledOn = false;
//         ledCtrl.Count = 0; // reset counter
//         digitalWrite(ledCtrl.ledPin, LOW);
//         Serial.println("LED OFF after 1 click");
//       }
//     }

//     ledCtrl.lastButtonState = switchState; // update state

 

//   }
// }



// CODE 3
// #include <Arduino.h>

// // Structure for LED + button control
// struct LedControl {
//   int ledPin;              // LED pin
//   int switchPin;           // Button pin
//   bool ledOn;              // LED state
//   bool buttonPressed;      // Track if button is held
//   unsigned long pressTime; // When button was pressed
//   bool flagOn;             // One flag for both actions
// };

// LedControl ledCtrl = {
//   .ledPin = 2,             
//   .switchPin = 13,         
//   .ledOn = false,          
//   .buttonPressed = false,  
//   .pressTime = 0,          
//   .flagOn = false          
// };

// void setup() {
//   pinMode(ledCtrl.switchPin, INPUT_PULLUP); // active LOW
//   pinMode(ledCtrl.ledPin, OUTPUT);
//   digitalWrite(ledCtrl.ledPin, LOW);        // LED starts OFF
//   Serial.begin(115200);
// }

// void loop() {
//   unsigned long now = millis();
//   int switchState = digitalRead(ledCtrl.switchPin);

//   // Button just pressed → store time
//   if (switchState == LOW && ledCtrl.buttonPressed==false) {
//     ledCtrl.pressTime = now;
//     ledCtrl.buttonPressed = true;
//   }

//   // Button just released → check duration
//   if (switchState == HIGH && ledCtrl.buttonPressed==true) {
//     ledCtrl.buttonPressed = false;
//     unsigned long duration = now - ledCtrl.pressTime;

//     if (duration > 2000) {           // Long press → LED ON
//       ledCtrl.flagOn = true;
//       ledCtrl.ledOn = true;
//     }
//     else if (duration >= 500 && duration <= 1000) { // Short press → LED OFF
//       ledCtrl.flagOn = true;
//       ledCtrl.ledOn = false;
//     }
//   }

//   // Handle flag (one flag for both ON and OFF)
//   if (ledCtrl.flagOn) {
//     if (ledCtrl.ledOn) {
//       digitalWrite(ledCtrl.ledPin, HIGH);
//       Serial.println("LED turned ON (long press)");
//     } else {
//       digitalWrite(ledCtrl.ledPin, LOW);
//       Serial.println("LED turned OFF (short press)");
//     }
//     ledCtrl.flagOn = false; // reset flag
//   }
// }


// CODE 2
#include <Arduino.h>

const int BUTTON_PIN = 13;     // Active-low button
const int LED_PIN    = 2;      // LED pin

// Timings
const unsigned long SCAN_INTERVAL = 20;          // ms, for button polling
const unsigned long DOUBLE_PRESS_WINDOW = 400;   // ms, max gap between clicks for double press
const unsigned long BLINK_INTERVAL = 300;        //ms, blink ON/OFF period

// State machine
enum State {
  LED_OFF,
  LED_ON,
  LED_BLINKING
};

State currentState = LED_OFF;

// Variables
int lastBtn = HIGH;              // last button reading
bool risingEdgeEvent = false;

unsigned long lastScan = 0;
unsigned long lastPressTime = 0;
bool waitingForSecondPress = false;

unsigned long lastBlinkTime = 0;
bool ledOutput = LOW;   // actual LED output state when blinking

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // active-low
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

void loop() {
  unsigned long now = millis();

  // ----------- Event Detection (poll button) -----------
  if (now - lastScan >= SCAN_INTERVAL) {
    lastScan = now;
    int reading = digitalRead(BUTTON_PIN);

    if (lastBtn == LOW && reading == HIGH) {
      risingEdgeEvent = true;  // rising edge
    }
    lastBtn = reading;
  }

  // ----------- Event Handling -----------
  if (risingEdgeEvent) {
    risingEdgeEvent = false; // consume event

    if (waitingForSecondPress && (now - lastPressTime <= DOUBLE_PRESS_WINDOW)) {
      // Double press detected → start blinking
      currentState = LED_BLINKING;
      waitingForSecondPress = false;
      lastBlinkTime = now;
      ledOutput = HIGH;
      digitalWrite(LED_PIN, ledOutput);
    } 
    else {
      // First press → may be single press
      waitingForSecondPress = true;
      lastPressTime = now;

      if (currentState == LED_OFF) {
        digitalWrite(LED_PIN, HIGH);
        currentState = LED_ON;
      } 
      else if (currentState == LED_ON) {
        digitalWrite(LED_PIN, LOW);
        currentState = LED_OFF;
      } 
      else if (currentState == LED_BLINKING) {
        // Single press while blinking → stop and turn OFF
        digitalWrite(LED_PIN, LOW);
        currentState = LED_OFF;
      }
    }
  }

  // ----------- Handle Blinking -----------
  if (currentState == LED_BLINKING && (now - lastBlinkTime >= BLINK_INTERVAL)) {
    lastBlinkTime = now;
    ledOutput = !ledOutput;
    digitalWrite(LED_PIN, ledOutput);
  }

  // ----------- Reset waitingForSecondPress if timeout -----------
  if (waitingForSecondPress && (now - lastPressTime > DOUBLE_PRESS_WINDOW)) {
    waitingForSecondPress = false; // too late → treat as single press already handled
  }
}