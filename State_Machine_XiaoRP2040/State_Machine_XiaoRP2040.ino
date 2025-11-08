// Simple RGB LED State Machine for XIAO RP2040
// Cycles through Red -> Green -> Blue every 'interval' milliseconds
// Sends state messages to the Serial Monitor

// Define the RGB LED pins for the onboard LED (on most Xiao RP2040 boards)
const int RED_PIN   = 17;  // GPIO 17
const int GREEN_PIN = 16;  // GPIO 16
const int BLUE_PIN  = 25;  // GPIO 25

// Define readable names for our three LED states
enum LedState {
  RED,
  GREEN,
  BLUE
};

LedState currentState = RED;       // Start with RED
unsigned long lastChangeTime = 0;  // Tracks when we last changed state
const unsigned long interval = 500; // 500 milliseconds between state changes

void setup() {
  // Set the RGB LED pins as OUTPUT
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
}

void loop() {
  // Check if it's time to move to the next state
  if (millis() - lastChangeTime >= interval) {
    // Advance to the next state
    switch (currentState) {
      case RED:
        digitalWrite(RED_PIN, LOW);
        digitalWrite(GREEN_PIN, HIGH);
        digitalWrite(BLUE_PIN, HIGH);
        currentState = GREEN;
        Serial.println("Changed state to GREEN");
        break;
      case GREEN:
        digitalWrite(RED_PIN, HIGH);
        digitalWrite(GREEN_PIN, LOW);
        digitalWrite(BLUE_PIN, HIGH);      
        currentState = BLUE;
        Serial.println("Changed state to BLUE");
        break;
      case BLUE:
        digitalWrite(RED_PIN, HIGH);
        digitalWrite(GREEN_PIN, HIGH);
        digitalWrite(BLUE_PIN, LOW);      
        currentState = RED;
        Serial.println("Changed state to RED");
        break;
    }

    // Update the last change time
    lastChangeTime = millis();
  }
}
