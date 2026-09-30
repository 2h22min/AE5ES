// Multifunction Shield has active-low LEDs
const int LED_ON = LOW;
const int LED_OFF = HIGH;

const int LED1_PIN = 13;
const int LED2_PIN = 12;
const int LED3_PIN = 11;
const int LED4_PIN = 10;

void setup() {
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);
  pinMode(LED4_PIN, OUTPUT);
  // Give outputs a known initial state
  digitalWrite(LED1_PIN, LED_OFF);
  digitalWrite(LED2_PIN, LED_OFF);
  digitalWrite(LED3_PIN, LED_OFF);
  digitalWrite(LED4_PIN, LED_OFF);
}

void loop() {
  for (int ms = 600; ms > 10; ms = ms/2) {
    digitalWrite(LED1_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED1_PIN, LED_OFF);
    digitalWrite(LED2_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED2_PIN, LED_OFF);
    digitalWrite(LED3_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED3_PIN, LED_OFF);
    digitalWrite(LED4_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED4_PIN, LED_OFF);
  }
  for (int ms = 15; ms < 600; ms = ms*2) {
    digitalWrite(LED1_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED1_PIN, LED_OFF);
    digitalWrite(LED2_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED2_PIN, LED_OFF);
    digitalWrite(LED3_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED3_PIN, LED_OFF);
    digitalWrite(LED4_PIN, LED_ON);
    delay(ms);
    digitalWrite(LED4_PIN, LED_OFF);
  }
}
