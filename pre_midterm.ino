#define SEG_A 3
#define SEG_B 4
#define SEG_C 5
#define SEG_D 6
#define SEG_E 7
#define SEG_F 8
#define SEG_G 9

uint8_t digitPatterns[10] = {
  0b0000001, // 0
  0b1001111, // 1
  0b0010010, // 2
  0b0000110, // 3
  0b1001100, // 4
  0b0100100, // 5
  0b0100000, // 6
  0b0001111, // 7
  0b0000000, // 8
  0b0000100  // 9
};

uint8_t segPins[7] = {SEG_A, SEG_B, SEG_C, SEG_D, SEG_E, SEG_F, SEG_G};

#define SET_PIN_OUTPUT(pin)      ((pin) < 8 ? (DDRD |= (1 << (pin))) : ((pin) < 14 ? (DDRB |= (1 << ((pin) - 8))) : 0))
#define RESET_PIN_OUTPUT(pin)    ((pin) < 8 ? (DDRD &= ~(1 << (pin))) : ((pin) < 14 ? (DDRB &= ~(1 << ((pin) - 8))) : 0))
#define SET_PIN_HIGH(pin)        ((pin) < 8 ? (PORTD |= (1 << (pin))) : ((pin) < 14 ? (PORTB |= (1 << ((pin) - 8))) : 0))
#define SET_PIN_LOW(pin)         ((pin) < 8 ? (PORTD &= ~(1 << (pin))) : ((pin) < 14 ? (PORTB &= ~(1 << ((pin) - 8))) : 0))

void setup() {
  for (int i = 0; i < 7; i++) {
    SET_PIN_OUTPUT(segPins[i]);
  }

  UBRR0H = (207 >> 8);
  UBRR0L = 207;

  UCSR0A |= (1 << U2X0); // Enable double speed mode
  UCSR0B |= (1 << TXEN0) | (1 << RXEN0); // Enable transmitter and receiver
  UCSR0B &= ~(1 << UCSZ02);
  UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00); // Set frame format: 8data, 1stop bit

  ADMUX |= (1 << REFS0);
  ADMUX &= ~(1 << REFS1); // AVcc with external capacitor at AREF pin
  ADMUX &= ~(1 << ADLAR); // Right adjust the result
  ADMUX &= (1111 << 4); // Select ADC0

  ADCSRA |= 0b111; // Prescaler of 128
  ADCSRA |= (1 << ADEN); // Enable ADC
}

void loop() {
    char buffer[1024];

    get_string(buffer, sizeof(buffer));
    char* ptr = buffer;
    while (*ptr) {
        ADCSRA |= (1<< ADSC);

        while (ADSC == 1){;}

        uint16_t adcResult = ADC;
        if (adcResult < 25) adcResult = 25;
        transmitADCResultAsString(adcResult);
        displayDigit(*ptr - '0');
        ptr++;
        delay(adcResult);
    }
}

void get_string(char* buffer, int size){
    uint8_t index = 0;
    char c;
    do{
    c = recieveByte();
    buffer[index++] = c;
    if (index >= size - 1) break;
    }while(c != '\n');
    buffer[index] = '\0';
    
}
void print_string(const char* str){
    char* msg = "recieved: ";
    while (*msg) {
        transmitByte(*msg++);
    }
    while(*str){
        transmitByte(*str++);
    }
}
void transmitByte(uint8_t data){
    while(! (UCSR0A & (1 << UDRE0))){;}
    UDR0 = data;
}

uint8_t recieveByte(){
    while(! (UCSR0A & (1 << RXC0))){;}
    return UDR0;
}
void displayDigit(int8_t number) {
  if (number < 0 || number > 9) {
    return;
  }
  for (int i = 0; i < 7; i++) {
    SET_PIN_HIGH(segPins[i]);
  }
  for (int i = 6; i >= 0; i--) {
    if (!(digitPatterns[number] & (1 << i))) {
      SET_PIN_LOW(segPins[6 - i]);
    }
  }
}

void transmitADCResultAsString(uint16_t value) {
    char buf[6];
    itoa(value, buf, 10); // Convert to decimal string
    print_string(buf);
    transmitByte('\n');   // Optional: send newline for clarity
}