#include <MultiFuncShield.h>

const unsigned long SECOND = 1000;
const unsigned long MIN_LED_DURATION = 100;
const unsigned long PAUSE_BLINK_INTERVAL = 400;
const int MIN_SEQUENCE_LENGTH = 3;
const int MAX_SEQUENCE_LENGTH = 15;

const int BUTTON_PRESSED = LOW;
const int BUTTON_RELEASED = HIGH;

const int LED_ON = LOW;
const int LED_OFF = HIGH;

const int BUZZER_ON = LOW;
const int BUZZER_OFF = HIGH;

const int BUTTON_1 = A1;
const int BUTTON_2 = A2;
const int BUTTON_3 = A3;
const int BUTTON_ACTION = BUTTON_2;

const int LED_D1 = 13;
const int LED_D2 = 12;
const int LED_D3 = 11;
const int LED_PLAY = 10;

const int BUZZER_OUT_PIN = 3;

const int STATE_IDLE            = 0;
const int STATE_LED_SEQUENCE    = 1;
const int STATE_GAME_PAUSE      = 2;
const int STATE_PLAYER_TURN     = 3;

int state = STATE_IDLE;
unsigned long LED_duration = SECOND;
unsigned long turn_timer = 0;
unsigned long startTime = 0;
int blinkingMode = 0;
int prevButtonState = BUTTON_RELEASED;
int currButtonState = BUTTON_RELEASED;
int lastPressedButton = -1;
int pressedButton = -1;
int rounds = 0;
int highScore = 0;
int sequence[MAX_SEQUENCE_LENGTH];
int sequenceIndex = -1;
int sequenceLength = 0;

void setup() {
  pinMode(BUTTON_1, INPUT);
  pinMode(BUTTON_2, INPUT);
  pinMode(BUTTON_3, INPUT);

  pinMode(LED_D1, OUTPUT);
  pinMode(LED_D2, OUTPUT);
  pinMode(LED_D3, OUTPUT);
  pinMode(LED_PLAY, OUTPUT);

  pinMode(BUZZER_OUT_PIN, OUTPUT);

  Serial.begin(9600);
  MFS.initialize();
  randomSeed(analogRead(0));
}

void loop() {
  taskInputs();
  taskSequence();
  taskIndicators();
}

void taskInputs() {
  readButtonPress();
  // toggle button press
  if (prevButtonState == BUTTON_RELEASED && currButtonState == BUTTON_PRESSED) {
    delay(20); // give mechanical contacts time to settle for simple debounce
    lastPressedButton = pressedButton;
    readButtonPress();
    if (pressedButton == lastPressedButton) {
      if (digitalRead(BUTTON_ACTION) == BUTTON_PRESSED) { // start/pause/resume
        if (state == STATE_IDLE) {
          state = STATE_LED_SEQUENCE;
        } else
        if (state == STATE_LED_SEQUENCE) state = STATE_GAME_PAUSE; else
        if (state == STATE_GAME_PAUSE) state = STATE_LED_SEQUENCE;
      }
      // player inputs during turn
      if (state == STATE_PLAYER_TURN) {
        switch (pressedButton) {
          case 1:
            digitalWrite(LED_D1, LED_ON);
            break;
          case 2:
            digitalWrite(LED_D2, LED_ON);
            break;
          case 3:
            digitalWrite(LED_D3, LED_ON);
            break;
        }
        Serial.print("Pressed button: ");
        Serial.println(pressedButton);
        delay(100);
        if (pressedButton == sequence[sequenceIndex]) {
          sequenceIndex--;
          if (sequenceIndex < 0) { // round passed
            state = STATE_LED_SEQUENCE;
            digitalWrite(LED_D1, LED_OFF);
            digitalWrite(LED_D2, LED_OFF);
            digitalWrite(LED_D3, LED_OFF);
          }
        } else {
          state = STATE_IDLE;
        }
        pressedButton = -1;
      }
    }
  }
  if (state == STATE_PLAYER_TURN && (millis() - startTime) >= turn_timer) {
    Serial.println("Time is up");
    state = STATE_IDLE;
  }
  prevButtonState = currButtonState;
  lastPressedButton = pressedButton;
}

void readButtonPress() {
  currButtonState = BUTTON_PRESSED;
  if (digitalRead(BUTTON_1) == BUTTON_PRESSED) {
    pressedButton = 1;
  } else if (digitalRead(BUTTON_2) == BUTTON_PRESSED) {
    pressedButton = 2;
  } else if (digitalRead(BUTTON_3) == BUTTON_PRESSED) {
    pressedButton = 3;
  } else {
    pressedButton = -1;
    currButtonState = BUTTON_RELEASED;
  }
}

void taskSequence() {
  if (state != STATE_LED_SEQUENCE) return;
  if (sequenceIndex < 0) { // set next sequence
    LED_duration = SECOND - (100*rounds);
    if (LED_duration < MIN_LED_DURATION) LED_duration = MIN_LED_DURATION;
    Serial.print("\nLED duration: ");
    Serial.println(LED_duration);
    sequenceLength = (rounds++ + MIN_SEQUENCE_LENGTH);
    if (sequenceLength > MAX_SEQUENCE_LENGTH) sequenceLength = MAX_SEQUENCE_LENGTH;
    sequenceIndex = sequenceLength - 1;
    turn_timer = 0;
    Serial.print("Next sequence: ");
    for (int i = sequenceIndex; i >= 0; i--) {
      sequence[i] = (random(3)+1);
      turn_timer += SECOND;
      Serial.print(sequence[i]); 
    }
    Serial.println();
    startTime = millis();
  } else if ((millis() - startTime) >= LED_duration) {
    sequenceIndex--;
    digitalWrite(LED_D1, LED_OFF);
    digitalWrite(LED_D2, LED_OFF);
    digitalWrite(LED_D3, LED_OFF);
    delay(60);
    startTime = millis();
    if (sequenceIndex < 0) {
      state = STATE_PLAYER_TURN;
      sequenceIndex = sequenceLength - 1;
    }
  }
}

void taskIndicators() {
  if (state == STATE_LED_SEQUENCE) {
    MFS.write(rounds);
    switch (sequence[sequenceIndex]) {
      case 1:
        digitalWrite(LED_D1, LED_ON);
        break;
      case 2:
        digitalWrite(LED_D2, LED_ON);
        break;
      case 3:
        digitalWrite(LED_D3, LED_ON);
        break;
    }
  }  else {
    digitalWrite(LED_D1, LED_OFF);
    digitalWrite(LED_D2, LED_OFF);
    digitalWrite(LED_D3, LED_OFF);
  }
  if (state == STATE_GAME_PAUSE) {
    MFS.write("PAUSE");
    sequenceIndex = sequenceLength - 1; // restart sequence display on resume
    digitalWrite(LED_PLAY, blinkingMode);
    if (millis() - startTime >= PAUSE_BLINK_INTERVAL) {
      blinkingMode = blinkingMode ^ 1;
      startTime = millis();
    }
  } else if (state == STATE_PLAYER_TURN) {
    MFS.write("PLAY");
    digitalWrite(LED_PLAY, LED_ON);
  } else {
    digitalWrite(LED_PLAY, LED_OFF);
  }
  if (state == STATE_IDLE) {
    if (rounds > 0) { // game over
      digitalWrite(BUZZER_OUT_PIN, BUZZER_ON);
      delay(30);
      digitalWrite(BUZZER_OUT_PIN, BUZZER_OFF);
      if (rounds > highScore) highScore = rounds;
    }
    rounds = 0;
    sequenceIndex = -1;
    MFS.write(highScore);
  }
}
