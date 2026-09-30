const int LED_ON = LOW;
const int LED_OFF = HIGH;

const int LED_READY = 13;
const int LED_RUNNING = 12;
const int LED_ALARM = 11;

void setup() {
  pinMode(LED_READY, OUTPUT);
  pinMode(LED_RUNNING, OUTPUT);
  pinMode(LED_ALARM, OUTPUT);

  digitalWrite(LED_READY, LED_OFF);
  digitalWrite(LED_RUNNING, LED_OFF);
  digitalWrite(LED_ALARM, LED_OFF);
}

void loop() {
  digitalWrite(LED_READY, LED_ON);
  delay(2000); // READY state LED continously on
  digitalWrite(LED_READY, LED_OFF);
 
  digitalWrite(LED_RUNNING, LED_ON);
  delay(2000); // RUNNING state LED continously on
  digitalWrite(LED_RUNNING, LED_OFF);
  
  for (int i = 0; i < 4; i++) { // ALARM state LED blinking
    digitalWrite(LED_ALARM, LED_ON);
    delay(250);
    digitalWrite(LED_ALARM, LED_OFF);
    delay(250);
  }
}
