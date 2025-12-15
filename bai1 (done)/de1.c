#include <io.h>
#include <alcd.h>
#include <delay.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define PIN_DHT PINB.7
#define PORT_DHT PORTB.7
#define DDR_DHT DDRB.7

// Nút menu
#define BT1 PINB.2
#define BT2 PINB.3
#define BT3 PINB.0

// Keypad 0–8 (gi?ng code m?t kh?u)
int keypad[3][3] = {
    { '0','3','6' },
    { '1','4','7' },
    { '2','5','8' }
};

unsigned char nhietdo = 0, doam = 0;
unsigned char nhietdo_set = 25;   // m?c d?nh
unsigned char doam_set = 60;      // m?c d?nh
int checksum = 0;
char x = 0;

// ====================== DHT11 ======================
char dht11(unsigned char *nhietdo, unsigned char *doam){
    int i, j;
    int buffer[5] = {0,0,0,0,0};

    // bu?c 1
    DDR_DHT = 1;
    PORT_DHT = 1;
    delay_us(60);

    // bu?c 2
    PORT_DHT = 0;
    delay_ms(25);

    // bu?c 3
    DDR_DHT = 0;
    PORT_DHT = 1;

    // check pin
    delay_us(60);
    if (PIN_DHT) return 0;
    else while (!(PIN_DHT));
    delay_us(60);
    if (!PIN_DHT) return 0;
    else while ((PIN_DHT));

    for (i = 0; i < 5; ++i) {
        for (j = 0; j < 8; ++j) {
            while (!(PIN_DHT));
            delay_us(50);
            if (PIN_DHT) {
                buffer[i] |= (1 << (7 - j));
                while ((PIN_DHT));
            }
        }
    }

    checksum = buffer[0] + buffer[1] + buffer[2] + buffer[3];
    if (checksum != buffer[4]) return 0;

    *nhietdo = buffer[2];
    *doam = buffer[0];
    return 1;
}

// ====================== HI?N TH? GIÁ TR? Ð?T + TH?C ======================
void hien_thi_day_du() {
    lcd_clear();

    // Dòng 1: T:xx S:yy
    lcd_gotoxy(0,0);
    lcd_putsf("T:");
    lcd_putchar(nhietdo/10 + '0');
    lcd_putchar(nhietdo%10 + '0');

    lcd_putsf(" S:");
    lcd_putchar(nhietdo_set/10 + '0');
    lcd_putchar(nhietdo_set%10 + '0');

    // Dòng 2: H:xx S:yy
    lcd_gotoxy(0,1);
    lcd_putsf("H:");
    lcd_putchar(doam/10 + '0');
    lcd_putchar(doam%10 + '0');

    lcd_putsf(" S:");
    lcd_putchar(doam_set/10 + '0');
    lcd_putchar(doam_set%10 + '0');
}

// ====================== C?P NH?T DHT VÀ HI?N TH? ======================
void cap_nhat_dht_va_hien_thi() {
    x = dht11(&nhietdo, &doam);
    hien_thi_day_du();
    delay_ms(1000);
}

// ====================== BÀN PHÍM ======================
unsigned char BUTTON()
{
    char a;
    int i, j;

    for(j = 0; j < 3; j++)
    {
        if(j == 0) PORTF = 0b11111101; // PF1 = 0
        if(j == 1) PORTF = 0b11110111; // PF3 = 0
        if(j == 2) PORTF = 0b11011111; // PF5 = 0

        delay_ms(10);

        for(i = 0; i < 3; i++)
        {
            if(i == 0) {
                a = PINF & 0x04; // PF2
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
            if(i == 1) {
                a = PINF & 0x10; // PF4
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
            if(i == 2) {
                a = PINF & 0x01; // PF0
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
        }
    }
    return 0;
}

// ====================== NH?P 2 CH? S? ======================
unsigned char nhap_2_so(const char *title)
{
    char s[3];
    int index = 0;

    lcd_clear();
    lcd_puts(title);
    delay_ms(800);

    lcd_clear();
    lcd_putsf("Nhap: ");

    while(index < 2)
    {
        unsigned char key = BUTTON();
        if(key != 0)
        {
            s[index] = key;
            lcd_gotoxy(6 + index, 0);
            lcd_putchar(key);
            index++;

            // ? CH? NH? PHÍM
            while(BUTTON() != 0);
            delay_ms(150);
        }
    }

    s[2] = '\0';
    return (unsigned char)atoi(s);
}

// ====================== MAIN ======================
void main(void)
{
    lcd_init(16);

    // c?u hình keypad
    DDRF = 0b11101010;      // PF1, PF3, PF5 output; PF2, PF4, PF0 input
    PORTF = 0b00010101;     // b?t pull-up cho c?t

    // nút BT1, BT2, BT3 input + pull-up
    DDRB &= ~( (1<<2) | (1<<3) | (1<<0) );
    PORTB |=  (1<<2) | (1<<3) | (1<<0);

    // hi?n th? l?n d?u
    cap_nhat_dht_va_hien_thi();

    while(1)
    {
        // c?p nh?t DHT + hi?n th? l?i
        cap_nhat_dht_va_hien_thi();

        // ====================== MENU ======================
        if (BT1 == 0)   // m? menu
        {
            lcd_clear();
            lcd_putsf("1.SET T/H");
            lcd_gotoxy(0,1);
            lcd_putsf("2.TEMP 3.HUMI");
            delay_ms(1500);

            // ch? BT2 ho?c BT3
            while(1)
            {
                if (BT2 == 0)   // cài nhi?t d?
                {
                    nhietdo_set = nhap_2_so("SET TEMP");
                    hien_thi_day_du();
                    delay_ms(1500);
                    break;
                }

                if (BT3 == 0)   // cài d? ?m
                {
                    doam_set = nhap_2_so("SET HUMI");
                    hien_thi_day_du();
                    delay_ms(1500);
                    break;
                }
            }
        }
    }
}
