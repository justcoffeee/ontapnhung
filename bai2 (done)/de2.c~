/*
 * de2.c
 *
 * Created: 12/20/2024 6:21:19 PM
 * Author: truon
 */

#include <io.h>
#include <delay.h>
#include <alcd.h> 
int curSpeed = 25;
void adjustSpeed(int speed) {
    OCR0 = 255 - speed;
}

void speedUpdater() {
    int newSpeed = curSpeed;
    while(newSpeed < 255){
        newSpeed = curSpeed + curSpeed / 5; 
        if (newSpeed > 255) newSpeed = 255; 
        curSpeed = newSpeed;
        adjustSpeed(newSpeed); 
        delay_ms(1000); 
    }
    adjustSpeed(255); 
    delay_ms(2000); 
    adjustSpeed(0); 
}


void main(void)
{
 // Please write your application code here  
    DDRB.4 = 1;
    ASSR=0<<AS0;
    TCCR0=(1<<WGM00) | (1<<COM01) | (1<<COM00) | (0<<WGM01) | (1<<CS02) | (0<<CS01) | (0<<CS00);
    TCNT0=0x00;
    adjustSpeed(0);
    lcd_init(16);  
    lcd_clear(); 
    lcd_gotoxy(1,0);  
    lcd_putsf("Dang say ... "); 
    speedUpdater();
    lcd_clear();
    lcd_gotoxy(1,0);
    lcd_putsf("Say xong ! ");
    delay_ms(2000);
    lcd_clear(); 
}
