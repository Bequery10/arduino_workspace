#define LED_PIN1 3
#define LED_PIN2 6
#define LED_PIN3 9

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
  set_output_pin(LED_PIN1);
  set_output_pin(LED_PIN2);
  set_output_pin(LED_PIN3);
}

void loop() {
  delay(1000);
  reset_pin(LED_PIN3);
  set_pin(LED_PIN1);
  delay(1000);
  reset_pin(LED_PIN1);
  set_pin(LED_PIN2);
  delay(1000);
  reset_pin(LED_PIN2);
  set_pin(LED_PIN3);
}