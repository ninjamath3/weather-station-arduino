volatile byte postscaler=0;
void setup() {
  Serial.begin(9600);
  pinMode(2,INPUT_PULLUP); //INT0
  pinMode(3,INPUT_PULLUP); //INT

  attachInterrupt(digitalPinToInterrupt(2), interrupt0, FALLING);
  attachInterrupt(digitalPinToInterrupt(3), interrupt1, FALLING);

  noInterrupts();

  TCCR2A &= 0b11111100;
  TCCR2B &= 0b11101111;
  TCCR2B |= 0b00000111;
  TIMSK2 |= 0b00000001; 
  interrupts();

}

ISR(TIMER2_OVF_vect) {
  TCNT2 = 131;
  if (postscaler<125) postscaler++;
  else {
    postscaler = 0;
    Serial.println("coucou");
  }
}
void interrupt0(){
  Serial.println("Interrupt 0");
}


void interrupt1(){
  Serial.println("Interrupt 1");
}


void loop() {
}
