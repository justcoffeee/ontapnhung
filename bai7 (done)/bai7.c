#include <io.h>
#include <delay.h>
#include <alcd.h>

#define ICR3   (*(volatile unsigned int *)0x94)
#define OCR3A  (*(volatile unsigned int *)0x88)

// ====== BÀN PHÍM GI? NGUYÊN ======
int keypad[3][3] = {
    { '0','3','6' },
    { '1','4','7' },
    { '2','5','8' }
};

// ====== CHÂN MOTOR & SERVO ======
#define DIR_1   PORTB.4   // Motor di?u hu?ng PB4
#define SV_1    OCR3A     // Servo PC7 (OC3A)

// ====== QUÉT BÀN PHÍM ======
unsigned char BUTTON() {
    char a;
    int i, j;
    for(j=0; j<3; j++) {
        if(j==0) PORTF = 0b11111101; 
        if(j==1) PORTF = 0b11110111; 
        if(j==2) PORTF = 0b11011111; 
        delay_ms(10);

        for(i=0; i<3; i++) {
            if(i==0) { a = PINF & 0x04; if(a == 0) { delay_ms(150); return keypad[j][i]; } }
            if(i==1) { a = PINF & 0x10; if(a == 0) { delay_ms(150); return keypad[j][i]; } }
            if(i==2) { a = PINF & 0x01; if(a == 0) { delay_ms(150); return keypad[j][i]; } }
        }
    }
    return 0;
}

// ====== BI?N T?NG ======
unsigned char tang_hien_tai = 1;
unsigned char tang_duoc_chon = 0;

// ====== HI?N TH? ======
void hien_thi_tang() {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("tang hien tai:");
    lcd_putchar(tang_hien_tai + '0');

    lcd_gotoxy(0,1);
    lcd_putsf("tang duoc chon:");
    lcd_putchar(tang_duoc_chon + '0');
}

void hien_thi_dang_di_chuyen() {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("Dang di chuyen...");
}

void hien_thi_den_tang(unsigned char t) {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("Den tang ");
    lcd_putchar(t + '0');
    delay_ms(1500);
}

// ====== SERVO ======
void servo_init() {
    TCCR3A = (1<<COM3A1);
    TCCR3B = (1<<WGM33)|(1<<WGM32)|(1<<CS31); // Prescaler 8
    ICR3 = 20000; // 20ms
}

void servo_goc(int goc) {
    int pwm = 1000 + (goc * 1000) / 180;
    SV_1 = pwm;
}

// ====== MAIN ======
void main(void) {

    lcd_init(16);

    // Bàn phím gi? nguyên
    DDRF  = 0b11101010;
    PORTF = 0b00010101;

    // Motor PB4
    DDRB.4 = 1;

    // Servo PC7
    DDRC.7 = 1;
    servo_init();

    hien_thi_tang();

    while(1) {

        unsigned char key = BUTTON();

        // Nh?p t?ng
        if(key >= '0' && key <= '8') {
            tang_duoc_chon = key - '0';
            hien_thi_tang();
            delay_ms(300);
        }

        // ====== THANG ÐANG DI CHUY?N ======
        if(tang_hien_tai != tang_duoc_chon) {

            hien_thi_dang_di_chuyen();

            DIR_1 = 1;        // B?t motor
            servo_goc(90);    // Xoay servo

            delay_ms(1000);

            if(tang_hien_tai < tang_duoc_chon) tang_hien_tai++;
            else tang_hien_tai--;

            hien_thi_tang();
            delay_ms(500);
        }

        // ====== Ð?N T?NG ======
        if(tang_hien_tai == tang_duoc_chon) {
            DIR_1 = 0;        // T?t motor
            servo_goc(0);     // Tr? servo v? v? trí ban d?u
            hien_thi_den_tang(tang_hien_tai);
        }
    }
}
