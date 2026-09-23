const int LED_PIN = 13;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  
  // first blink SOS
  for (int i=0; i<3; i++) {
    digitalWrite(LED_PIN, 1);
    delay(200); // Short flash
    digitalWrite(LED_PIN, 0);
    delay(200); // Pause between flashes
  }
  delay(400); // Pause between letters (600 =400+200)
  for (int i=0; i<3; i++) {
    digitalWrite(LED_PIN, 1);
    delay(600); // Long flash
    digitalWrite(LED_PIN, 0);
    delay(200);
  }
  delay(400);
  for (int i=0; i<3; i++) {
    digitalWrite(LED_PIN, 1);
    delay(200); // Short flash
    digitalWrite(LED_PIN, 0);
    delay(200);
  }
  delay(2800); // = wait 3 seconds before loop
}

// // SOS signal
// void loop() {
//   for (int i=0; i<3; i++) {
//     delay(200); // Pause between flashes
//     digitalWrite(LED_PIN, 1);
//     delay(200); // Short flash
//     digitalWrite(LED_PIN, 0);
//   }
//   delay(400); // Pause between letters (600 =400+200)
//   for (int i=0; i<3; i++) {
//     delay(200);
//     digitalWrite(LED_PIN, 1);
//     delay(600); // Long flash
//     digitalWrite(LED_PIN, 0);
//   }
//   delay(400);
//   for (int i=0; i<3; i++) {
//     delay(200);
//     digitalWrite(LED_PIN, 1);
//     delay(200); // Short flash
//     digitalWrite(LED_PIN, 0);
//   }
//   delay(1300); // Pause between complete signals (1500 =1300+200)
// }

// Morse J signal
void loop() {
  digitalWrite(LED_PIN, 1);
  delay(200); // Short flash
  digitalWrite(LED_PIN, 0);
  for (int i=0; i<3; i++) {
    delay(200); // Pause between flashes
    digitalWrite(LED_PIN, HIGH);
    delay(600); // Long flash
    digitalWrite(LED_PIN, LOW);
  }
  delay(1500); // Pause before repeating letter
}
