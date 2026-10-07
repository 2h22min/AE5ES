// Multifunction Shield has active-low buttons (pull-up resistor)
const int BUTTON_PRESSED = LOW;
const int BUTTON_RELEASED = HIGH;

const int LED_ON = LOW;
const int LED_OFF = HIGH;

const int BUTTON1_PIN = A1;
const int LED1_PIN = 13;

void setup() {
  pinMode(BUTTON1_PIN, INPUT);
  pinMode(LED1_PIN, OUTPUT);

  Serial.begin(9600); // transmission speed ("baud")
}

void loop() {
  int buttonState = digitalRead(BUTTON1_PIN);
  Serial.println(buttonState);
  delay(100);

  // // turn LED 1 on only while button 1 is pressed
  // if (buttonState == BUTTON_PRESSED)

  // turn LED 1 on only while button 1 is released
  if (buttonState == BUTTON_RELEASED)

  {
    digitalWrite(LED1_PIN, LED_ON);
  } else {
    digitalWrite(LED1_PIN, LED_OFF);
  }
}
