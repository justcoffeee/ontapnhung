#include <io.h>
#include <delay.h>
#include <alcd.h>
#include <eeprom.h>  // dùng dúng API: eeprom_read_byte/eeprom_write_byte

#define LEDR PORTD.4
#define LEDG PORTD.5
#define LEDLCD PORTD.7 
#define RL1 PORTC.3

// Ð?a ch? EEPROM cho 3 ký t? m?t kh?u
#define EE_ADDR0 0x00
#define EE_ADDR1 0x01
#define EE_ADDR2 0x02

int dem, x = 0, dem_1;
char pass[4] = {0};
char saved_pass[4] = {0};

int keypad[3][3] = {
    { '0','3','6' },
    { '1','4','7' },
    { '2','5','8' }
};

interrupt [TIM0_OVF] void timer0_ovf_isr(void){
    TCNT0 = 0x06;
    if (x == 1) {
        dem_1++;
        if (dem_1 == 10) { dem++; dem_1 = 0; }
        if (dem == 100) { LEDR = 1; }
        if (dem == 200) { LEDR = 0; }
        if (dem == 300) { LEDG = 1; }
        if (dem == 400) { LEDG = 0; dem = 0; }
    }
}

unsigned char BUTTON() {
    char a;
    int i, j;
    for(j=0; j<3; j++) {
        if(j==0) PORTF = 0b11111101; // PF1=0
        if(j==1) PORTF = 0b11110111; // PF3=0
        if(j==2) PORTF = 0b11011111; // PF5=0
        delay_ms(10);
        for(i=0; i<3; i++) {
            if(i==0) { a = PINF & 0x04; if(a == 0) { delay_ms(150); return keypad[j][i]; } } // PF2
            if(i==1) { a = PINF & 0x10; if(a == 0) { delay_ms(150); return keypad[j][i]; } } // PF4
            if(i==2) { a = PINF & 0x01; if(a == 0) { delay_ms(150); return keypad[j][i]; } } // PF0
        }
    }
    return 0;
}

// Ð?c m?t kh?u dã luu (3 ký t?) t? EEPROM
void read_saved_password() {
    saved_pass[0] = eeprom_read_byte(EE_ADDR0);
    saved_pass[1] = eeprom_read_byte(EE_ADDR1);
    saved_pass[2] = eeprom_read_byte(EE_ADDR2);
    saved_pass[3] = '\0';
    // N?u EEPROM tr?ng (0xFF), d?t m?c d?nh "108"
    if (saved_pass[0] == 0xFF && saved_pass[1] == 0xFF && saved_pass[2] == 0xFF) {
        saved_pass[0] = '1';
        saved_pass[1] = '0';
        saved_pass[2] = '8';
    }
}

// Luu m?t kh?u m?i (3 ký t?) vào EEPROM
void save_new_password(char *new_pass) {
    eeprom_write_byte(EE_ADDR0, new_pass[0]);
    eeprom_write_byte(EE_ADDR1, new_pass[1]);
    eeprom_write_byte(EE_ADDR2, new_pass[2]);
    lcd_clear();
    lcd_putsf("Mat khau da luu");
    delay_ms(2000);
}

void main(void) {
    int index, solansai;
    unsigned char y;

    lcd_init(16);
    LEDLCD = 1;
    DDRF  = 0b11101010;
    PORTF = 0b00010101;
    DDRB = 0x00;
    DDRD = 0xFF;
    DDRC = 0xFF;
    PORTB = 0x0D;

    ASSR = 0<<AS0;
    TCCR0 = 0x03;
    TCNT0 = 0x06;
    OCR0 = 0x00;
    TIMSK = 0x01;
    ETIMSK = 0x00;

    solansai = 0;
    #asm("sei")

    read_saved_password();  // n?p m?t kh?u hi?n t?i t? EEPROM

Start:
    if (solansai > 3) { x = 1; RL1 = 1; }
    
    lcd_clear();
    lcd_putsf("Nhap mat khau");
    delay_ms(1500);

    lcd_clear();
    y = 0;
    index = 0;

    while(1) {
        unsigned char key = BUTTON();

        if(key != 0) {
            pass[index] = key;

            lcd_gotoxy(y, 0);
            lcd_putchar(key);
            delay_ms(500);
            lcd_gotoxy(y, 0);
            lcd_putchar('*');

            y++;
            index++;

            if(index == 3) {
                pass[3] = '\0';

                lcd_clear();

                // Cho phép m? b?ng mk m?c d?nh "108" ho?c mk EEPROM
                if ((pass[0]==saved_pass[0] && pass[1]==saved_pass[1] && pass[2]==saved_pass[2]) ||
                    (pass[0]=='1' && pass[1]=='0' && pass[2]=='8')) {

                    lcd_putsf("Mat khau dung");
                    RL1 = 0;
                    solansai = 0;
                    delay_ms(1500);

                    // Nh?p m?t kh?u m?i d? luu
                    lcd_clear();
                    lcd_putsf("Nhap mk moi:");
                    delay_ms(800);

                    index = 0;
                    y = 0;
                    while(index < 3) {
                        key = BUTTON();
                        if(key != 0) {
                            pass[index] = key;
                            lcd_gotoxy(y, 1);
                            lcd_putchar(key);
                            delay_ms(400);
                            lcd_gotoxy(y, 1);
                            lcd_putchar('*');
                            y++;
                            index++;
                        }
                    }
                    pass[3] = '\0';
                    save_new_password(pass);
                    read_saved_password(); // c?p nh?t bi?n saved_pass sau khi luu
                    goto Start;

                } else {
                    lcd_putsf("Mat khau sai");
                    delay_ms(1000);
                    lcd_clear();
                    solansai++;
                    lcd_putsf("Sai lan: ");
                    lcd_putchar(solansai + '0');
                    delay_ms(1500);
                    goto Start;
                }
            }
        }
    }
}
