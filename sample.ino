#define SET_PIN(port) ((port) > 7 ? (PORTB |= (1 << ((port) - 8))) : (PORTD |= (1 << (port))))
#define RESET_PIN(port) ((port) > 7 ? (PORTB &= ~(1 << ((port) - 8))) : (PORTD &= ~(1 << (port))))
#define SET_IO(port) ((port) > 7 ? (DDRB |= (1 << ((port) - 8))) : (DDRD |= (1 << (port))))
#define RESET_IO(port) ((port) > 7 ? (DDRB &= ~(1 << ((port) - 8))) : (DDRD &= ~(1 << (port))))

void setup() {
  Serial.begin(9600);
  
  // Example usage:
  SET_IO(8);    // Set pin 8 as output (PORTB bit 0)
  SET_IO(3);    // Set pin 3 as output (PORTD bit 3)
  
  SET_PIN(8);   // Set pin 8 HIGH
  RESET_PIN(3); // Set pin 3 LOW
}

void loop() {
  SET_PIN(8);
  delay(500);
  RESET_PIN(8);
  delay(500);
}