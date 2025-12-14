#include <mega128.h>
#include <alcd.h>
#include <delay.h>

unsigned char toc_do = 0;  // t?c d? d?ng co (%)

void hien_thi_giat() {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("Che do: dang giat");

    lcd_gotoxy(0,1);
    lcd_putsf("Toc do: ");
    lcd_putchar((toc_do/10) + '0');  // hàng ch?c
    lcd_putchar((toc_do%10) + '0');  // hàng don v?
    lcd_putsf("%");
}

void main() {
    lcd_init(16);

    while (1) {
        hien_thi_giat();

        // Tang t?c m?i giây 20%
        if (toc_do < 100) {
            toc_do += 20;
        } else {
            toc_do = 100; // Gi?i h?n t?i da
        }

        delay_ms(1000);
    }
}
