#define SEG_A 5
#define SEG_B 7
#define SEG_C 12
#define SEG_D 3
#define SEG_E 2
#define SEG_F 4
#define SEG_G 6

#define RED_LED 8
#define YELLOW_LED 9
#define GREEN_LED 10

bool digitPatterns[10][7] = {
  {0, 0, 0, 0, 0, 0, 1},
  {1, 0, 0, 1, 1, 1, 1},
  {0, 0, 1, 0, 0, 1, 0},
  {0, 0, 0, 0, 1, 1, 0},
  {1, 0, 0, 1, 1, 0, 0},
  {0, 1, 0, 0, 1, 0, 0},
  {0, 1, 0, 0, 0, 0, 0},
  {0, 0, 0, 1, 1, 1, 1},
  {0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 1, 0, 0}
};

int segmentPins[7] = {SEG_A, SEG_B, SEG_C, SEG_D, SEG_E, SEG_F, SEG_G};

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
  for (int i = 0; i < 7; i++) {
    set_pin_io(segmentPins[i]);
    set_pin(segmentPins[i]);
  }

}

void loop() {
  for (int digit = 9; digit >= 0; digit--) {
    displayDigit(digit);
  }
}

void displayDigit(int digit) {
  for (int i = 0; i < 7; i++) {
    set_pin(segmentPins[i]);
  }
  
  for (int i = 0; i < 7; i++) {
    if (digitPatterns[digit][i] == 0) {
      reset_pin(segmentPins[i]);
    }
  }
}