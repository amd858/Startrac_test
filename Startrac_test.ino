#include <Keypad.h>

// Define ROWS & COLS based on your keypad
const byte ROWS = 1; 
const byte COLS = 3; 

// Define Keypad Button Mapping
char keys[ROWS][COLS] = {
  {'S', 'T', '+'}  // Start (S), Stop (T), Plus (+)
};

// Define ROW and COLUMN Pins
byte rowPins[ROWS] = {4};  
byte colPins[COLS] = {11, 10, 12};  

// Initialize Keypad
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// 74HC4066 Control Pins (Active HIGH)
#define CONTROL_A0 A1  // Start
#define CONTROL_A1 A0  // Stop
#define CONTROL_A2 A2  // Plus

void setup() {
  Serial.begin(115200);

  // Set 74HC4066 control pins as OUTPUT
  pinMode(CONTROL_A0, OUTPUT);
  pinMode(CONTROL_A1, OUTPUT);
  pinMode(CONTROL_A2, OUTPUT);

  // Default: Keep all switches OFF (LOW)
  digitalWrite(CONTROL_A0, LOW);
  digitalWrite(CONTROL_A1, LOW);
  digitalWrite(CONTROL_A2, LOW);

  Serial.println("System Ready... Type 's', 't', or '+' in Serial to send commands.");
}

void loop() {
  readKeypad();          // Check keypad presses
  checkSerialCommand();  // Check Serial input
}

// Function to read the keypad
void readKeypad() {
  char key = keypad.getKey();

  if (key) { 
    Serial.print("Button Pressed: ");
    Serial.println(key);
    sendCommand(key);
  }
}

// Function to check Serial input for manual commands
void checkSerialCommand() {
  if (Serial.available()) {
    char command = Serial.read();
    Serial.print("Serial Command: ");
    Serial.println(command);
    sendCommand(command);
  }
}

// Function to send command based on input
void sendCommand(char key) {
  switch (key) {
    case 'S': case 's':  // Start Button
      Serial.println("Sending: START");
      triggerButton(CONTROL_A0);
      break;
      
    case 'T': case 't':  // Stop Button
      Serial.println("Sending: STOP");
      triggerButton(CONTROL_A1);
      break;
      
    case '+':  // Plus Button
      Serial.println("Sending: INCREASE");
      triggerButton(CONTROL_A2);
      break;

    default:
      Serial.println("Unknown command.");
      break;
  }
}

// Function to trigger a button press via 74HC4066
void triggerButton(int pin) {
  digitalWrite(pin, HIGH);  // Activate button (Switch ON)
  delay(500);               // Hold for 500ms
  digitalWrite(pin, LOW);   // Release button (Switch OFF)
}
