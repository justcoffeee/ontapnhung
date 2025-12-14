#include <io.h>
#include <delay.h>
#include <alcd.h>

int keypad[3][3] = {
    { '0','3','6' },
    { '1','4','7' },
    { '2','5','8' }
};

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
    unsigned char x;   // v? tr� con tr? tr�n LCD d�ng 0

    lcd_init(16);

    // PF5 PF3 PF1 output (d�ng)
    // PF4 PF2 PF0 input (c?t)
    DDRF  = 0b11101010;
    PORTF = 0b00010101;

Start:

    lcd_clear();
    lcd_putsf("Nhap mat khau");
    delay_ms(1500);

    lcd_clear();
    x = 0;
    index = 0;

    while(1)
    {
        unsigned char key = BUTTON();

        if(key != 0)
        {
            pass[index] = key;

            lcd_gotoxy(x, 0);
            lcd_putchar(key);

            delay_ms(500);

            lcd_gotoxy(x, 0);
            lcd_putchar('*');

            x++;
            index++;

            if(index == 3)
            {
                pass[3] = '\0';

                lcd_clear();

                if(pass[0]=='1' && pass[1]=='0' && pass[2]=='8')
                    lcd_putsf("Mat khau dung");
                else
                    lcd_putsf("Mat khau sai");

                delay_ms(2000);
                goto Start;
            }
        }
    }
}
