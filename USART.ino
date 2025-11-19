#define SEG_A 3
#define SEG_B 6
#define SEG_C 9
#define SEG_D 10
#define SEG_E 8
#define SEG_F 7
#define SEG_G 5

#define SET_PIN_IO(pin_number) \
  do { \
    if ((pin_number) < 8) { DDRD |= (1 << (pin_number)); } \
    else if ((pin_number) < 14) { DDRB |= (1 << ((pin_number) - 8)); } \
  } while (0)

#define RESET_PIN_IO(pin_number) \
  do { \
    if ((pin_number) < 8) { DDRD &= ~(1 << (pin_number)); } \
    else if ((pin_number) < 14) { DDRB &= ~(1 << ((pin_number) - 8)); } \
  } while (0)

#define SET_PIN(pin_number) \
  do { \
    if ((pin_number) < 8) { PORTD |= (1 << (pin_number)); } \
    else if ((pin_number) < 14) { PORTB |= (1 << ((pin_number) - 8)); } \
  } while (0)

#define RESET_PIN(pin_number) \
  do { \
    if ((pin_number) < 8) { PORTD &= ~(1 << (pin_number)); } \
    else if ((pin_number) < 14) { PORTB &= ~(1 << ((pin_number) - 8)); } \
  } while (0)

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

uint8_t data;

// USART debug print helpers
void usart_send_char(char c) {
  while (!(UCSR0A & (1 << UDRE0))) {;}
  UDR0 = c;
}

void usart_send_string(const char* s) {
  while (*s) {
    usart_send_char(*s++);
  }
}

void displayDigit(int digit) {
  for (int i = 0; i < 7; i++) {
    SET_PIN(segmentPins[i]);
  }

  if (digit >= 0 && digit <= 9) {
    for (int i = 0; i < 7; i++) {
      if (digitPatterns[digit][i] == 0) {
        RESET_PIN(segmentPins[i]);
      }
    }
  }
}

void clearDisplay() {
  for (int i = 0; i < 7; i++) {
    SET_PIN(segmentPins[i]);
  }
}

void initUSART() {
  UBRR0H = (uint8_t)(207 >> 8);
  UBRR0L = (uint8_t)207;
  UCSR0A = (1 << U2X0);
  UCSR0B = (1 << RXEN0) | (1 << TXEN0);
  UCSR0C = (1 << UCSZ00) | (1 << UCSZ01);
}

uint8_t recieve_8_bit() {
  while (!(UCSR0A & (1 << RXC0))) {;}
  return UDR0;
}

void setup() {
  initUSART();
  for (int i = 0; i < 7; i++) {
    SET_PIN_IO(segmentPins[i]);
    SET_PIN(segmentPins[i]);
  }
  usart_send_string("USART Initialized\r\n");
}

void loop() {
  data = recieve_8_bit();
  usart_send_string("Received char: ");
  usart_send_char(data);
  usart_send_string("\r\n");

  // If 'd' or 'D', clear display
  if (data == 'd' || data == 'D') {
    usart_send_string("Clearing display\r\n");
    clearDisplay();
    return;
  }

  // If digit, process and display
  if (data >= '0' && data <= '9') {
    int digit = data - '0';
    usart_send_string("Displaying digit: ");
    usart_send_char(data);
    usart_send_string("\r\n");

    if (digit == 8) {
      displayDigit(4);
      usart_send_string("Special case: 8 -> 4\r\n");
      delay(1000);
    }
    else if (digit == 4) {
      usart_send_string("Special case: 4 -> 4,3,2,1,0\r\n");
      for (int d = 4; d >= 0; d--) {
        displayDigit(d);
        delay(1000);
      }
    }
    else {
      displayDigit(digit);
      delay(1000);
    }
  }
}