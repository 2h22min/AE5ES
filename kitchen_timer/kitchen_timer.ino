const int LED_ON = LOW;
const int LED_OFF = HIGH;

const int BUTTON_PRESSED = LOW;
const int BUTTON_RELEASED = HIGH;

const int LED_READY = 13;
const int LED_RUNNING = 12;
const int LED_ALARM = 11;
const int LED_PRESS = 10;

const int BUTTON_START_STOP = A1;
const int BUTTON_RESET = A2;
const int BUTTON_ALARM = A3;

int blinkingMode = 0;
bool running = false; // (= ready state)
int prevButtonState = BUTTON_RELEASED;
int currButtonState = BUTTON_RELEASED;
int pressCount = 0;

void setup() {
  pinMode(BUTTON_START_STOP, INPUT);
  pinMode(BUTTON_RESET, INPUT);
  pinMode(BUTTON_ALARM, INPUT);

  pinMode(LED_READY, OUTPUT);
  pinMode(LED_RUNNING, OUTPUT);
  pinMode(LED_ALARM, OUTPUT);
  pinMode(LED_PRESS, OUTPUT);

  digitalWrite(LED_READY, LED_ON); // starts on
  digitalWrite(LED_RUNNING, LED_OFF); // starts off
  digitalWrite(LED_ALARM, LED_OFF);
  digitalWrite(LED_PRESS, LED_OFF);

  Serial.begin(9600);
}

void loop() {
  // remember the previous state
  prevButtonState = currButtonState;
  currButtonState = digitalRead(BUTTON_START_STOP);

  // start/stop toggle button press
  if (prevButtonState == BUTTON_RELEASED && currButtonState == BUTTON_PRESSED){
    running = !running;
    pressCount++;
    Serial.println(running);
    Serial.print("START/STOP presses: "); 
    Serial.println(pressCount); 
    digitalWrite(LED_PRESS, LED_ON);
  } else {
    delay(100);
    digitalWrite(LED_PRESS, LED_OFF);
  }

  // reset button to ready state
  if (digitalRead(BUTTON_RESET) == BUTTON_PRESSED){
    running = false;
  }

  if (running){
    digitalWrite(LED_READY, LED_OFF);
    digitalWrite(LED_RUNNING, LED_ON);
  } else {  
    digitalWrite(LED_READY, LED_ON);
    digitalWrite(LED_RUNNING, LED_OFF);
  }

  // alarm test push button
  if (digitalRead(BUTTON_ALARM) == BUTTON_PRESSED){
    digitalWrite(LED_ALARM, LED_ON);
  } else {
    digitalWrite(LED_ALARM, LED_OFF);
  }

  // // when START/STOP and RESET are pushed simultaneously,
  // // the program is blocked blinking both LEDs alternatedly
  // while (digitalRead(BUTTON_START_STOP) == BUTTON_PRESSED &&
  //   digitalRead(BUTTON_RESET) == BUTTON_PRESSED)
  // {
  //   blinkingMode = ~blinkingMode; // invert bit
  //   digitalWrite(LED_READY, ~blinkingMode);
  //   digitalWrite(LED_RUNNING, blinkingMode);
  //   delay(70);
  // }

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
