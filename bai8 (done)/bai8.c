#include <io.h>
#include <delay.h>
#include <alcd.h>

/* ===== TH?I GIAN GI? L?P ===== */
unsigned char hour   = 6;
unsigned char minute = 59;
unsigned char second = 58;
int i;
/* ===== B?NG MÃ LED 7 ÐO?N (abcdefg) ===== */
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

/* ===== XU?T MÃ ÐO?N ===== */
void output_segments(unsigned char code) {
    if (code & (1<<0)) PORTF |= (1<<1); else PORTF &= ~(1<<1);
    if (code & (1<<1)) PORTF |= (1<<5); else PORTF &= ~(1<<5);
    if (code & (1<<2)) PORTA |= (1<<7); else PORTA &= ~(1<<7);
    if (code & (1<<3)) PORTD |= (1<<1); else PORTD &= ~(1<<1);
    if (code & (1<<4)) PORTD |= (1<<2); else PORTD &= ~(1<<2);
    if (code & (1<<5)) PORTF |= (1<<2); else PORTF &= ~(1<<2);
    if (code & (1<<6)) PORTD |= (1<<3); else PORTD &= ~(1<<3);
}

/* ===== CH?N LED ===== */
void select_digit(unsigned char pos) {
    PORTF &= ~((1<<0)|(1<<3)|(1<<4)|(1<<6));
    if(pos==1) PORTF |= (1<<0);
    if(pos==2) PORTF |= (1<<3);
    if(pos==3) PORTF |= (1<<4);
    if(pos==4) PORTF |= (1<<6);
}

/* ===== HI?N TH? LED 7 ÐO?N HH:MM ===== */
void display_time_led(unsigned char h, unsigned char m) {
    select_digit(1);
    output_segments(seg_code[h/10]);
    delay_ms(2);

    select_digit(2);
    output_segments(seg_code[h%10]);
    delay_ms(2);

    select_digit(3);
    output_segments(seg_code[m/10]);
    delay_ms(2);

    select_digit(4);
    output_segments(seg_code[m%10]);
    delay_ms(2);
}

/* ===== HI?N TH? LCD ===== */
void lcd_show_time(unsigned char h, unsigned char m) {
    lcd_gotoxy(0,0);
    lcd_putsf("Time: ");
    lcd_putchar(h/10 + '0');
    lcd_putchar(h%10 + '0');
    lcd_putchar(':');
    lcd_putchar(m/10 + '0');
    lcd_putchar(m%10 + '0');
}

void lcd_show_countdown(unsigned char s) {
    lcd_gotoxy(0,1);
    if (s > 0) {
        lcd_putsf("Con ");
        lcd_putchar(s + '0');
        lcd_putsf("s cho ca an ");
    } else {
        lcd_putsf("Cho ca an!   ");
    }
}

/* ===== MAIN ===== */
void main(void) {

    lcd_init(16);
    lcd_clear();

    DDRF = 0xFF;
    DDRA |= (1<<7);
    DDRD |= (1<<1)|(1<<2)|(1<<3);

    while(1) {

        /* Quét LED liên t?c */
        for(i=0;i<125;i++) {
            display_time_led(hour, minute);
        }

        /* Hi?n th? LCD */
        lcd_show_time(hour, minute);

        if(hour==7 && minute==0 && second<=2)
            lcd_show_countdown(second);
        else {
            lcd_gotoxy(0,1);
            lcd_putsf("Dang doi gio an");
        }

        /* C?p nh?t th?i gian */
        delay_ms(1000);
        second++;
        if(second==60) {
            second=0;
            minute++;
            if(minute==60) {
                minute=0;
                hour++;
                if(hour==24) hour=0;
            }
        }
    }
}
