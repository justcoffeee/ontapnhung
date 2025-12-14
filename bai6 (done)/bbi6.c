#include <io.h>
#include <delay.h>
#include <alcd.h>

#define LEDLCD PORTD.7

// Bàn phím gi? nguyên
int keypad[3][3] = {
    { '0','3','6' },
    { '1','4','7' },
    { '2','5','8' }
};

// Quét phím gi? nguyên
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

unsigned char tang_hien_tai = 1;
unsigned char tang_duoc_chon = 0;

void hien_thi() {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("tang hien tai:");
    lcd_putchar(tang_hien_tai + '0');

    lcd_gotoxy(0,1);
    lcd_putsf("tang duoc chon:");
    lcd_putchar(tang_duoc_chon + '0');
}

void main(void) {

    lcd_init(16);
    LEDLCD = 1;

    // Gi? nguyên c?u hình bàn phím
    DDRF  = 0b11101010;
    PORTF = 0b00010101;

    hien_thi();

    while(1) {

        unsigned char key = BUTTON();

        // N?u nh?n phím h?p l? (0–8)
        if(key >= '0' && key <= '8') {
            tang_duoc_chon = key - '0';
            hien_thi();
            delay_ms(300);
        }

        // Thang di lên
        if(tang_hien_tai < tang_duoc_chon) {
            tang_hien_tai++;
            hien_thi();
            delay_ms(1000);
        }

        // Thang di xu?ng
        else if(tang_hien_tai > tang_duoc_chon) {
            tang_hien_tai--;
            hien_thi();
            delay_ms(1000);
        }
    }
}
