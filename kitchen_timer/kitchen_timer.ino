const int LED_ON = LOW;
const int LED_OFF = HIGH;

const int BUTTON_PRESSED = LOW;

const int LED_READY = 13;
const int LED_RUNNING = 12;
const int LED_ALARM = 11;

const int BUTTON_START = A1;
const int BUTTON_STOP = A2;
const int BUTTON_ALARM = A3;

int blinkingMode = 0;

void setup() {
  pinMode(BUTTON_START, INPUT);
  pinMode(BUTTON_STOP, INPUT);
  pinMode(BUTTON_ALARM, INPUT);

  pinMode(LED_READY, OUTPUT);
  pinMode(LED_RUNNING, OUTPUT);
  pinMode(LED_ALARM, OUTPUT);

  digitalWrite(LED_READY, LED_ON); // starts on
  digitalWrite(LED_RUNNING, LED_OFF); // starts off
  digitalWrite(LED_ALARM, LED_OFF);
}

void loop() {
  // start/stop toggle buttons

  if (digitalRead(BUTTON_START) == BUTTON_PRESSED){
    digitalWrite(LED_READY, LED_OFF);
    digitalWrite(LED_RUNNING, LED_ON);
  }
  
  if (digitalRead(BUTTON_STOP) == BUTTON_PRESSED){
    digitalWrite(LED_READY, LED_ON);
    digitalWrite(LED_RUNNING, LED_OFF);
  }

  // alarm test push button
  if (digitalRead(BUTTON_ALARM) == BUTTON_PRESSED){
    digitalWrite(LED_ALARM, LED_ON);
  } else {
    digitalWrite(LED_ALARM, LED_OFF);
  }

  // when START and STOP are pushed simultaneously,
  // the program is blocked blinking both LEDs alternatedly
  while (digitalRead(BUTTON_START) == BUTTON_PRESSED &&
    digitalRead(BUTTON_STOP) == BUTTON_PRESSED)
  {
    blinkingMode = ~blinkingMode; // invert bit
    digitalWrite(LED_READY, ~blinkingMode);
    digitalWrite(LED_RUNNING, blinkingMode);
    delay(70);
  }

  // digitalWrite(LED_RUNNING, LED_ON);
  // delay(2000); // RUNNING state LED continously on
  
  // // briefly turn on all status LEDs when entering ALARM state
  // digitalWrite(LED_READY, LED_ON);
  // digitalWrite(LED_ALARM, LED_ON);
  // delay(400);
  // digitalWrite(LED_READY, LED_OFF);
  // digitalWrite(LED_RUNNING, LED_OFF);
  
  // for (int i = 0; i < 4; i++) { // ALARM state LED blinking
  //   digitalWrite(LED_ALARM, LED_ON);
  //   delay(200);
  //   digitalWrite(LED_ALARM, LED_OFF);
  //   delay(200);
  // }
}
