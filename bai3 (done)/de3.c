#include <io.h>
#include <alcd.h>
#include <delay.h>

#define RELAY_CAP_NUOC PORTC.3
#define RELAY_XA_NUOC PORTC.2
#define RELAY_DONG_CO_GIAT PORTC.1
#define RELAY_DONG_CO_VAT PORTC.0

void main(void)
{
lcd_init(16);
DDRC = 0x0F;
while (1)
    {
    // Please write your application code here 
        RELAY_CAP_NUOC = 1;
        lcd_gotoxy(0,0);   
        lcd_putsf("Cap nuoc...");
        delay_ms(2000);
        RELAY_CAP_NUOC = 0;
        lcd_clear();
        RELAY_XA_NUOC = 1; 
        lcd_putsf("Xa nuoc...");
        delay_ms(2000);
        RELAY_XA_NUOC = 0;
        lcd_clear();
        RELAY_DONG_CO_GIAT = 1; 
        lcd_putsf("Dong co giat...");
        delay_ms(2000);
        RELAY_DONG_CO_GIAT = 0;
        lcd_clear();
        RELAY_DONG_CO_VAT = 1;   
        lcd_putsf("Dong co vat...");
        delay_ms(2000);
        RELAY_DONG_CO_VAT = 0;
        lcd_clear();
    }
}