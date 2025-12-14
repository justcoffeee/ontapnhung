#include <io.h>
#include <delay.h>
#include <alcd.h>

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

interrupt [TIM0_OVF] void timer0_ovf_isr(void){
    TCNT0 = 0x06;
    if (x == 1) {
        dem_1++;
        if (dem_1 == 10) {
            dem++;
            dem_1 = 0;
        }
        if (dem == 100) {
            LEDR = 1;
        }
        if (dem == 200) {
            LEDR = 0;
        }
        if (dem == 300) {
            LEDG = 1;
        }
        if (dem == 400) {
            LEDG = 0;
            dem = 0;
        }
    }
}

unsigned char BUTTON()
{
    char a;
    int i, j;

    for(j=0; j<3; j++)
    {
        if(j==0) PORTF = 0b11111101; // PF1 = 0
        if(j==1) PORTF = 0b11110111; // PF3 = 0
        if(j==2) PORTF = 0b11011111; // PF5 = 0

        delay_ms(10);

        for(i=0; i<3; i++)
        {
            if(i==0) {
                a = PINF & 0x04; // PF2
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
            if(i==1) {
                a = PINF & 0x10; // PF4
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
            if(i==2) {
                a = PINF & 0x01; // PF0
                if(a == 0) { delay_ms(150); return keypad[j][i]; }
            }
        }
    }

    return 0;
}

void main(void)
{
    char pass[4] = {0};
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

                if(pass[0]=='1' && pass[1]=='0' && pass[2]=='8') {
                    lcd_putsf("Mat khau dung");
                    RL1 = 0;
                    solansai = 0;
                } else {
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
