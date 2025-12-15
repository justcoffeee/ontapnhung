/*
 * de2_fixed.c
 * Dieu khien dong co DC bang PWM
 * Tang toc 10% -> 100%, moi giay tang 20%
 */

#include <io.h>
#include <delay.h>
#include <alcd.h>

/* ================= PWM ================= */
void setSpeedPercent(unsigned char percent) {
    if (percent > 100) percent = 100;
    OCR0 = (percent * 255) / 100;   // Quy doi % -> PWM 8 bit
}

/* ================= MAIN ================= */
void main(void)
{
    unsigned char speed;

    /* ===== Khoi tao PWM (Timer0) ===== */
    DDRB.4 = 1;          // OC0 (PB4) output
    ASSR = 0x00;         // Dung clock noi
    TCCR0 = (1<<WGM00) | (1<<WGM01) |   // Fast PWM
            (1<<COM01) |               // Non-inverting mode
            (1<<CS02);                 // Prescaler 256
    TCNT0 = 0x00;
    setSpeedPercent(0);

    /* ===== Khoi tao LCD ===== */
    lcd_init(16);
    lcd_clear();

    /* ===== Bat dong co ===== */
    lcd_gotoxy(0,0);
    lcd_putsf("Dang say...");

    /* ===== Tang toc tu 10% -> 100% ===== */
    for (speed = 10; speed <= 100; speed += 20) {
        setSpeedPercent(speed);
        delay_ms(1000);   // moi buoc cach nhau 1 giay
    }

    /* ===== Chay 100% trong 2 giay ===== */
    delay_ms(2000);

    /* ===== Dung dong co ===== */
    setSpeedPercent(0);

    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("Say xong!");

    while (1) {
        // dung chuong trinh tai day
    }
}
