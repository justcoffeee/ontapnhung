#include <io.h>
#include <delay.h>
#include <alcd.h>
#include <eeprom.h>

#define LEDR PORTD.4
#define LEDG PORTD.5
#define LEDLCD PORTD.7 
#define RL1 PORTC.3

int dem, x = 0, dem_1;

int keypad[3][3] = {
    { '0','3','6' },
    { '1','4','7' },
    { '2','5','8' }
};

// ================= TIMER ISR =================
interrupt [TIM0_OVF] void timer0_ovf_isr(void){
    TCNT0 = 0x06;
    if (x == 1) {
        dem_1++;
        if (dem_1 == 10) {
            dem++;
            dem_1 = 0;
        }
        if (dem == 100) LEDR = 1;
        if (dem == 200) LEDR = 0;
        if (dem == 300) LEDG = 1;
        if (dem == 400) {
            LEDG = 0;
            dem = 0;
        }
    }
}

// ================= Ð?C PHÍM =================
unsigned char BUTTON()
{
    char a;
    int i, j;

    for(j=0; j<3; j++)
    {
        if(j==0) PORTF = 0b11111101;
        if(j==1) PORTF = 0b11110111;
        if(j==2) PORTF = 0b11011111;

        delay_ms(10);

        for(i=0; i<3; i++)
        {
            if(i==0) {
                a = PINF & 0x04;
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
            if(i==1) {
                a = PINF & 0x10;
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
            if(i==2) {
                a = PINF & 0x01;
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
        }
    }

    return 0;
}

// ================= LUU M?T KH?U M?C Ð?NH 108 =================
void write_default_password() {
    eeprom_write_byte(0, '1');
    eeprom_write_byte(1, '0');
    eeprom_write_byte(2, '8');
}

// ================= Ð?C M?T KH?U T? EEPROM =================
void read_password(char *pass) {
    pass[0] = eeprom_read_byte(0);
    pass[1] = eeprom_read_byte(1);
    pass[2] = eeprom_read_byte(2);
    pass[3] = '\0';
}

// ================= MAIN =================
void main(void)
{
    char pass[4] = {0};
    char stored_pass[4] = {0};
    int index;
    int solansai;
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

    // ================= L?N Ð?U CH?Y: GHI M?T KH?U 108 =================
    if (eeprom_read_byte(0) == 0xFF ||
        eeprom_read_byte(1) == 0xFF ||
        eeprom_read_byte(2) == 0xFF)
    {
        write_default_password();
    }

Start:
    if (solansai > 3) {
        x = 1;
        RL1 = 1;    
    }

    lcd_clear();
    lcd_putsf("Nhap mat khau");
    delay_ms(1500);

    lcd_clear();
    y = 0;
    index = 0;

    while(1)
    {
        unsigned char key = BUTTON();

        if(key != 0)
        {
            pass[index] = key;

            lcd_gotoxy(y, 0);
            lcd_putchar(key);

            delay_ms(500);

            lcd_gotoxy(y, 0);
            lcd_putchar('*');

            y++;
            index++;

            if(index == 3)
            {
                pass[3] = '\0';
                lcd_clear();

                // Ð?c m?t kh?u dã luu
                read_password(stored_pass);

                // So sánh
                if(pass[0]==stored_pass[0] &&
                   pass[1]==stored_pass[1] &&
                   pass[2]==stored_pass[2])
                {
                    lcd_putsf("Mat khau dung");
                    RL1 = 0;
                    solansai = 0;
                } 
                else {
                    lcd_putsf("Mat khau sai");
                    delay_ms(1000);
                    lcd_clear();
                    solansai++;
                    lcd_putsf("So lan sai ");
                    lcd_putchar(solansai + '0');
                }

                delay_ms(2000);
                goto Start;
            }
        }
    }
}
