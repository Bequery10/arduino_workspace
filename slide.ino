#define port 3
bool current_state = false
bool old_state = false
unsigned int count = 0
void setup() {

  DDRB &= ~(1<<port)
  PORTB |= (1<<port)

  DDRD |= 0b0011110

}

void loop() {
  
  current_state = !(PINB & (1<<port);

  if( current_state && !old_state ){
      count++;
      count%=10;
      displayDigit(count);
  }
  
  old_state = current_state;


}
