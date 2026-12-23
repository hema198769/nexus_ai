/*
 * ============================================================================
 * AI SMART HOME AUTOMATION - ARDUINO HARDWARE CONTROLLER
 * ============================================================================
 * Target Boards: Arduino Uno, Nano, Mega, Leonardo, Pro Mini
 * Hardware:
 *   1. LED Light (Living Room Light)  -> Pin 8 (+ 220Ω / 330Ω Resistor)
 *   2. DC Motor Fan (Bedroom Fan)     -> Pin 9 (via Relay Module / Transistor / Motor Driver)
 *
 * Gesture Commands Supported over USB Serial (9600 Baud):
 *   - "LIGHT_ON"   / "OPEN_PALM"   -> Turns LED Light ON
 *   - "LIGHT_OFF"  / "CLOSED_FIST" -> Turns LED Light OFF
 *   - "FAN_ON"     / "THUMBS_UP"   -> Turns DC Motor ON
 *   - "FAN_OFF"    / "THUMBS_DOWN" -> Turns DC Motor OFF
 *   - "STATUS"                     -> Returns current device states
 * ============================================================================
 */

// ---------------------- PIN DEFINITIONS ----------------------
const int PIN_LED_LIGHT = 8;  // Digital Pin 8 -> Anode (+) of LED through 220Ω resistor
const int PIN_DC_MOTOR  = 9;  // Digital Pin 9 -> IN pin of Relay / Base of Transistor / Motor Driver

// If using an Active-LOW Relay for the DC motor, set this to true
const bool RELAY_ACTIVE_LOW = false;

// ---------------------- STATE VARIABLES ----------------------
bool lightState = false;
bool fanState = false;

void setup() {
  // Initialize Serial Communication at 9600 Baud Rate
  Serial.begin(9600);
  while (!Serial) {
    ; // Wait for serial port to connect (needed for native USB like Leonardo)
  }

  // Set pin modes
  pinMode(PIN_LED_LIGHT, OUTPUT);
  pinMode(PIN_DC_MOTOR, OUTPUT);

  // Initialize both devices to OFF
  setLight(false);
  setFan(false);

  // Send boot notification back to Dashboard / Bridge
  Serial.println("STATUS:ARDUINO_READY");
  Serial.println("INFO:Pins Configured - LED:Pin8, MOTOR:Pin9");
}

void loop() {
  // Check for incoming serial commands from Dashboard / Python Bridge
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim(); // Strip carriage returns and leading/trailing whitespace

    if (cmd.length() == 0) return;

    // Process Hand Gesture & Device Commands
    if (cmd.equalsIgnoreCase("LIGHT_ON") || cmd.equalsIgnoreCase("LIGHT:ON") || cmd.equalsIgnoreCase("OPEN_PALM")) {
      setLight(true);
      Serial.println("ACK:LIGHT=ON");
    }
    else if (cmd.equalsIgnoreCase("LIGHT_OFF") || cmd.equalsIgnoreCase("LIGHT:OFF") || cmd.equalsIgnoreCase("CLOSED_FIST")) {
      setLight(false);
      Serial.println("ACK:LIGHT=OFF");
    }
    else if (cmd.equalsIgnoreCase("FAN_ON") || cmd.equalsIgnoreCase("FAN:ON") || cmd.equalsIgnoreCase("THUMBS_UP")) {
      setFan(true);
      Serial.println("ACK:FAN=ON");
    }
    else if (cmd.equalsIgnoreCase("FAN_OFF") || cmd.equalsIgnoreCase("FAN:OFF") || cmd.equalsIgnoreCase("THUMBS_DOWN")) {
      setFan(false);
      Serial.println("ACK:FAN=OFF");
    }
    else if (cmd.equalsIgnoreCase("STATUS")) {
      sendStatus();
    }
    else {
      Serial.print("WARN:UNKNOWN_COMMAND:");
      Serial.println(cmd);
    }
  }
}

// ---------------------- HELPER FUNCTIONS ----------------------
void setLight(bool state) {
  lightState = state;
  digitalWrite(PIN_LED_LIGHT, state ? HIGH : LOW);
}

void setFan(bool state) {
  fanState = state;
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(PIN_DC_MOTOR, state ? LOW : HIGH);
  } else {
    digitalWrite(PIN_DC_MOTOR, state ? HIGH : LOW);
  }
}

void sendStatus() {
  Serial.print("STATE:LIGHT=");
  Serial.print(lightState ? "ON" : "OFF");
  Serial.print(",FAN=");
  Serial.println(fanState ? "ON" : "OFF");
}
