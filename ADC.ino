uint8_t data;
char string[32];
uint8_t index;

void initUSART() {
  // Set baud rate to 9600 for 16MHz clock: UBRR0 = 207
  UBRR0H = (uint8_t)(207 >> 8);
  UBRR0L = (uint8_t)207;

  UCSR0A = (1 << U2X0); // Double speed mode

  UCSR0B = (1 << RXEN0) | (1 << TXEN0);
  UCSR0C = (1 << UCSZ00) | (1 << UCSZ01); // 8-bit data
}

void transmit_8_bit(uint8_t data) {
  while (!(UCSR0A & (1 << UDRE0))) {;}
  UDR0 = data;
}

uint8_t recieve_8_bit() {
  while (!(UCSR0A & (1 << RXC0))) {;}
  return UDR0;
}

void printString(char* string) {
  uint8_t i = 0;
  while (string[i]) {
    transmit_8_bit(string[i]);
    i++;
  }
}

void setup() {
  initUSART();
  index = 0;
}

void loop() {
  data = recieve_8_bit();
  string[index] = data;
  index++;

  if (data == '\n' || index >= 31) { // End on newline or buffer full
    string[index] = '\0'; // Null-terminate
    printString(string);
    index = 0;
  }
}