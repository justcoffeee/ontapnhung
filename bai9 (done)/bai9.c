/*
 * bai_9.c
 * Author: huycl
 */

#include <io.h>
#include <mega128.h>
#include <alcd.h>
#include <delay.h>

#define ICR3   (*(volatile unsigned int *)0x94)
#define OCR3A  (*(volatile unsigned int *)0x88)

// Nút nh?n
#define BT_1   PINB.2     // T?m d?ng
#define BT_2   PINB.3     // Cho an

// Motor PB4
#define MOTOR  PORTB.4

// Servo PC7 (OC3A)
#define SERVO  OCR3A

void servo_init() {
    // Fast PWM, TOP = ICR3
    TCCR3A = (1<<COM3A1);                 // PWM non-inverted t?i OC3A (PC7)
    TCCR3B = (1<<WGM33)|(1<<WGM32)|(1<<CS31); // Prescaler 8
    ICR3 = 20000;                         // 20ms (50Hz)
}

void servo_goc(int goc) {
    // goc = 0–180 d?
    int pwm = 1000 + (goc * 1000) / 180;  // 1000–2000us
    SERVO = pwm;
}

void main(void)
{
    // LCD
    lcd_init(16);

    // C?u hình nút nh?n PB1, PB2
    DDRB.2 = 0; PORTB.2 = 1;   // BT_1
    DDRB.3 = 0; PORTB.3 = 1;   // BT_2

    // Motor PB4
    DDRB.4 = 1;

    // Servo PC7
    DDRC.7 = 1;
    servo_init();

    while (1)
    {
        // ======= NÚT T?M D?NG =======
        if (BT_1 == 0) {
            lcd_clear();
            lcd_gotoxy(0,0);
            lcd_putsf("Tam dung");
            delay_ms(500);
        }

        // ======= NÚT CHO AN =======
        if (BT_2 == 0) {
            lcd_clear();
            lcd_gotoxy(0,0);
            lcd_putsf("Dang cho ca an...");

            // Motor quay
            MOTOR = 1;
            delay_ms(1500);
            MOTOR = 0;

            // Servo xoay
            servo_goc(90);
            delay_ms(1000);
            servo_goc(0);

            delay_ms(500);
        }
    }
}
