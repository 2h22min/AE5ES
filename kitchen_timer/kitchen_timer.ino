#include <MultiFunctionShield.h>

// create object of the shield
MultiFunctionShield MFS;

const unsigned long TIMER_DURATION = 5000;
const unsigned long ALARM_INTERVAL = 300;

const int LED_ON = LOW;
const int LED_OFF = HIGH;

const int BUTTON_PRESSED = LOW;
const int BUTTON_RELEASED = HIGH;

const int BUZZER_ON = LOW;
const int BUZZER_OFF = HIGH;

const int LED_READY = 13;
const int LED_RUNNING = 12;
const int LED_ALARM = 11;
const int LED_PRESS = 10;

const int BUTTON_START_STOP = A1;
const int BUTTON_RESET = A2;
const int BUTTON_ALARM = A3;

const int BUZZER_OUT_PIN = 3;

const int STATE_READY = 0;
const int STATE_RUNNING = 1;
const int STATE_ALARM = 2;

int blinkingMode = 0;
int state = STATE_READY;
int prevButtonState = BUTTON_RELEASED;
int currButtonState = BUTTON_RELEASED;
int pressCount = 0;
int displaySeconds = 0;

unsigned long startTime = 0;
unsigned long previousTime = 0;
unsigned long currentTime = 0;
unsigned long elapsedCountdown = 0;

void setup() {
  pinMode(BUTTON_START_STOP, INPUT);
  pinMode(BUTTON_RESET, INPUT);
  pinMode(BUTTON_ALARM, INPUT);

  pinMode(LED_READY, OUTPUT);
  pinMode(LED_RUNNING, OUTPUT);
  pinMode(LED_ALARM, OUTPUT);
  pinMode(LED_PRESS, OUTPUT);

  pinMode(BUZZER_OUT_PIN, OUTPUT);

  digitalWrite(LED_PRESS, LED_OFF);
  digitalWrite(BUZZER_OUT_PIN, BUZZER_OFF);

  Serial.begin(9600);
  MFS.begin();
  MFS.Clear();
}

void loop() {
  MFS.Display(displaySeconds);
  // remember the previous state
  prevButtonState = currButtonState;
  currButtonState = digitalRead(BUTTON_START_STOP);

  // start/stop toggle button press
  if (prevButtonState == BUTTON_RELEASED && currButtonState == BUTTON_PRESSED){
    delay(20); // give mechanical contacts time to settle for simple debounce

    if (digitalRead(BUTTON_START_STOP) == BUTTON_PRESSED){
      if (state == STATE_READY){
        startTime = millis();
        state = STATE_RUNNING;
        Serial.print("Timer started at: ");
        Serial.println(startTime); 
      } else if (state == STATE_RUNNING){
        state = STATE_READY;
      }
      pressCount++;
      Serial.print("START/STOP presses: ");
      Serial.println(pressCount);
      digitalWrite(LED_PRESS, LED_ON);
    }
  } else {
    delay(100);
    digitalWrite(LED_PRESS, LED_OFF);
  }

  // reset button to ready state
  if (digitalRead(BUTTON_RESET) == BUTTON_PRESSED){
    state = STATE_READY;
  }

  if (state == STATE_READY){  
    digitalWrite(LED_READY, LED_ON);
    digitalWrite(LED_RUNNING, LED_OFF);
    digitalWrite(LED_ALARM, LED_OFF);
    digitalWrite(BUZZER_OUT_PIN, BUZZER_OFF);
    displaySeconds = TIMER_DURATION / 1000; //  configured duration in seconds

    // alarm test push button
    if (digitalRead(BUTTON_ALARM) == BUTTON_PRESSED){
      digitalWrite(LED_ALARM, LED_ON);
    } else {
      digitalWrite(LED_ALARM, LED_OFF);
    }

  } else if (state == STATE_RUNNING) {
    digitalWrite(LED_READY, LED_OFF);
    digitalWrite(LED_RUNNING, LED_ON);
    currentTime = millis();
    elapsedCountdown = currentTime - startTime;
    // end state after interval has elapsed
    if (elapsedCountdown >= TIMER_DURATION) {
      // briefly turn on all status LEDs when entering ALARM state
      digitalWrite(LED_READY, LED_ON);
      digitalWrite(LED_ALARM, LED_ON);
      delay(400);
      digitalWrite(LED_READY, LED_OFF);
      digitalWrite(LED_RUNNING, LED_OFF);
      state = STATE_ALARM;
      Serial.print("Timer reached ALARM at: "); 
      Serial.println(currentTime);
    } else if (currentTime - previousTime >= 1000) {  // once per second
      previousTime = currentTime;
      Serial.print("Elapsed countdown time: "); 
      Serial.println(elapsedCountdown);
      displaySeconds = (TIMER_DURATION
        - elapsedCountdown + 999) / 1000;  //  natural remaining seconds
    }
  } else if (state == STATE_ALARM){
    displaySeconds = 0;
    if (millis() - previousTime >= ALARM_INTERVAL) {
      blinkingMode = blinkingMode ^ 1; // invert (xor) bit
      digitalWrite(LED_ALARM, blinkingMode);
      digitalWrite(BUZZER_OUT_PIN, blinkingMode);
      previousTime = millis();
    }
  }

  // // when START/STOP and RESET are pushed simultaneously,
  // // the program is blocked blinking both LEDs alternatedly
  // while (digitalRead(BUTTON_START_STOP) == BUTTON_PRESSED &&
  //   digitalRead(BUTTON_RESET) == BUTTON_PRESSED)
  // {
  //   blinkingMode = blinkingMode ^ 1; // invert bit
  //   digitalWrite(LED_READY, ~blinkingMode);
  //   digitalWrite(LED_RUNNING, blinkingMode);
  //   delay(70);
  // }
}
