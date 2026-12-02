// print value of timer2 counter to Serial line
void setup() {
  Serial.begin(115200);
  
  TCCR2A = 0; // = normal mode
  TCCR2B = 0;
  TCNT2 = 0;

  // Select prescaler 1024
  TCCR2B |= (1 << CS22) | (1 << CS21) | (1 << CS20);
}

void loop() {
  int k = 50;
  while (k > 0) {
    k--;
    Serial.println(TCNT2);
    delay(1);
  }
  // pause to see results in Serial plotter every 50 values printed
  delay(5000);
}
