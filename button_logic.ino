
#define input_port 2
#define output_port 9
void set_pin_io(unsigned int pin_number) {
  if (pin_number < 8) {
    DDRD |= (1 << pin_number);
  } else if (pin_number < 14) {
    DDRB |= (1 << (pin_number - 8));
  }
}

void reset_pin_io(unsigned int pin_number) {
  if (pin_number < 8) {
    DDRD &= ~(1 << pin_number);
  } else if (pin_number < 14) {
    DDRB &= ~(1 << (pin_number - 8));
  }
}

void set_pin(unsigned int pin_number) {
  if (pin_number < 8) {
    PORTD |= (1 << pin_number);
  } else if (pin_number < 14) {
    PORTB |= (1 << (pin_number - 8));
  }
}

void reset_pin(unsigned int pin_number) {
  if (pin_number < 8) {
    PORTD &= ~(1 << pin_number);
  } else if (pin_number < 14) {
    PORTB &= ~(1 << (pin_number - 8));
  }
}

void setup() {
  reset_pin_io(input_port);  // Added semicolon
  set_pin(input_port);       // Added semicolon
  
  set_pin_io(output_port);
}

void loop() {
  if (!(PIND & (1 << input_port))) {  // Added parentheses
    
    // Fixed: Check PORTB for pin 9, not PORTD
    if (!(PORTB & (1 << (output_port - 8)))) {
      set_pin(output_port);     // Turn ON when OFF
    } else {
      reset_pin(output_port);   // Turn OFF when ON
    }
  }

}
