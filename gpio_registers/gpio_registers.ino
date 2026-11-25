void setup() {
  // configure LED 1-4 as outputs (PB5-PB2)
  DDRB |= (1 << DDB5) |
          (1 << DDB4) |
          (1 << DDB3) |
          (1 << DDB2);

  // configure button 1 (PC1) as input
  DDRC &= ~(1 << DDC1);

  // turn all LEDs off
  PORTB |= (1 << PORTB5) |
          (1 << PORTB4) |
          (1 << PORTB3) |
          (1 << PORTB2);
}

void loop() {
  // turn led 1 on
  PORTB &= ~(1 << PORTB5);
  delay(500);

  // turn led 1 off
  PORTB |= (1 << PORTB5);
  delay(500);

  // button 1 is pressed (low input bit)
  if ((PINC & (1 << PINC1)) == 0){
    // turn led 2 on
    PORTB &= ~(1 << PORTB4);
  } else {
    // turn led 2 off
    PORTB |= (1 << PORTB4);
  }
}
