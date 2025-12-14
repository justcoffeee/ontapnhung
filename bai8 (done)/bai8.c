#include <io.h>
#include <delay.h>
#include <alcd.h>

unsigned char hour = 6;
unsigned char minute = 59;
unsigned char second = 58;
unsigned char d1;
unsigned char d2;
unsigned char d3;
unsigned char d4;

// B?ng mã cho LED 7 do?n (abcdefg)
unsigned char seg_code[10] = {
    0b0111111, // 0
    0b0000110, // 1
    0b1011011, // 2
    0b1001111, // 3
    0b1100110, // 4
    0b1101101, // 5
    0b1111101, // 6
    0b0000111, // 7
    0b1111111, // 8
    0b1101111  // 9
};

// Xu?t d? li?u ra các do?n
void output_segments(unsigned char code, unsigned char led) {
    if (led == 1) PORTF |= (1<<0);
    if (led == 2) PORTF |= (1<<3);
    if (led == 3) PORTF |= (1<<4);
    if (led == 4) PORTF |= (1<<6);
    if (code & (1<<0)) PORTF |= (1<<1); else PORTF &= ~(1<<1); // a
    if (code & (1<<1)) PORTF |= (1<<5); else PORTF &= ~(1<<5); // b
    if (code & (1<<2)) PORTA |= (1<<7); else PORTA &= ~(1<<7); // c
    if (code & (1<<3)) PORTD |= (1<<1); else PORTD &= ~(1<<1); // d
    if (code & (1<<4)) PORTD |= (1<<2); else PORTD &= ~(1<<2); // e
    if (code & (1<<5)) PORTF |= (1<<2); else PORTF &= ~(1<<2); // f
    if (code & (1<<6)) PORTD |= (1<<3); else PORTD &= ~(1<<3); // g
}

// Ch?n LED
void select_digit(unsigned char pos) {
    PORTF &= ~((1<<0)|(1<<3)|(1<<4)|(1<<6)); // t?t h?t
    switch(pos) {
        case 1: PORTF |= (1<<0); break; // LED1
        case 2: PORTF |= (1<<3); break; // LED2
        case 3: PORTF |= (1<<4); break; // LED3
        case 4: PORTF |= (1<<6); break; // LED4
    }
}

// Hi?n th? HHMM tinh
void display_time_led(unsigned char h, unsigned char m) {
    unsigned char d1 = h / 10;   // ch? s? hàng ch?c gi?
    unsigned char d2 = h % 10;   // ch? s? hàng don v? gi?
    unsigned char d3 = m / 10;   // ch? s? hàng ch?c phút
    unsigned char d4 = m % 10;   // ch? s? hàng don v? phút

    // Hi?n th? l?n lu?t 4 ch? s?
    output_segments(seg_code[d1], 1);  // LED1: gi? hàng ch?c
    delay_ms(2);

    output_segments(seg_code[d2], 2);  // LED2: gi? hàng don v?
    delay_ms(2);

    output_segments(seg_code[d3], 3);  // LED3: phút hàng ch?c
    delay_ms(2);

    output_segments(seg_code[d4], 4);  // LED4: phút hàng don v?
    delay_ms(2);
}


// LCD
void lcd_print_time(unsigned char h, unsigned char m) {
    lcd_gotoxy(0,0);
    lcd_putsf("Time: ");
    lcd_putchar(h/10 + '0');
    lcd_putchar(h%10 + '0');
    lcd_putchar(':');
    lcd_putchar(m/10 + '0');
    lcd_putchar(m%10 + '0');
}

void lcd_countdown(unsigned char s) {
    lcd_gotoxy(0,1);
    if (s > 0) {
        lcd_putsf("Con ");
        lcd_putchar(s + '0');
        lcd_putsf("s cho ca an");
    } else {
        lcd_putsf("Cho ca an!");
    }
}

void main(void) {
    lcd_init(16);
    lcd_clear();

    DDRF = 0xFF;
    DDRA |= (1<<7);
    DDRD |= (1<<1)|(1<<2)|(1<<3);

    while(1) {
        lcd_print_time(hour, minute);
        if (hour == 7 && minute == 0 && second <= 2) {
            lcd_countdown(second);
        } else {
            lcd_gotoxy(0,1);
            lcd_putsf("Dang cho...");
        }
        
        d1 = hour / 10;   // ch? s? hàng ch?c gi?
        d2 = hour % 10;   // ch? s? hàng don v? gi?
        d3 = minute / 10;   // ch? s? hàng ch?c phút
        d4 = minute % 10;   // ch? s? hàng don v? phút
        
        output_segments(d1, d1);
        output_segments(d2, d2);
        output_segments(d3, d3);
        output_segments(d4, d4);

        delay_ms(1000);
        second++;
        if (second == 60) {
            second = 0;
            minute++;
            if (minute == 60) {
                minute = 0;
                hour++;
                if (hour == 24) hour = 0;
            }
        }
    }
}