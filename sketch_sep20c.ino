



const int SW_pin = 2; // digital pin connected to switch output
const int X_pin = A1; // analog pin connected to X output
const int Y_pin = A0; // analog pin connected to Y output

// RGB LED pins (must be PWM pins like 9, 10, 11)
const int R_pin = 9;
const int G_pin = 10;
const int B_pin = 11;

bool ledOn = true;
int buttonState;
int lastButtonReading = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // ms

void setup() {
  pinMode(SW_pin, INPUT_PULLUP);  // button with pull-up
  pinMode(R_pin, OUTPUT);
  pinMode(G_pin, OUTPUT);
  pinMode(B_pin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int reading = digitalRead(SW_pin);
  if (reading != lastButtonReading) {
    // button state changed, start debounce timer
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // stable state for longer than debounce time
    // detect a falling edge (HIGH -> LOW) = button press
    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        ledOn = !ledOn;
      }
    }
  }

  lastButtonReading = reading;  
  
  
  // Read joystick values
  int xValue = analogRead(X_pin); // 0–1023
  int yValue = analogRead(Y_pin); // 0–1023

  // Map joystick values to PWM (0–255)
  int redValue   = map(xValue, 0, 1023, 0, 255);
  int greenValue = map(yValue, 0, 1023, 0, 255);
  int blueValue  = map((xValue + yValue) / 2, 0, 1023, 0, 255);

  // Write to RGB LED
  if (ledOn) {
    analogWrite(R_pin, redValue);
    analogWrite(G_pin, greenValue);
    analogWrite(B_pin, blueValue);
  } else {
    analogWrite(R_pin, 0);
    analogWrite(G_pin, 0);
    analogWrite(B_pin, 0);
  }


  // Debugging output
  Serial.print("Button: "); Serial.print(buttonState);
  Serial.print(" | LEDon: "); Serial.print(ledOn);
  Serial.print(" | X: "); Serial.print(xValue);
  Serial.print(" | Y: "); Serial.print(yValue);
  Serial.print(" | R: "); Serial.print(redValue);
  Serial.print(" G: "); Serial.print(greenValue);
  Serial.print(" B: "); Serial.println(blueValue);


  delay(20);
}
