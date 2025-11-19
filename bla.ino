void setup() {
  // put your setup code here, to run once:
  DDRD |= (1<<0);
}

void loop() {
  // put your main code here, to run repeatedly:


  delay(15);
  PORTD = (1<<0);
  delay(15);
  PORTD = 0;
}
