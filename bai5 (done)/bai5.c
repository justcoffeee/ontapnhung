#include <mega128.h>
#include <alcd.h>
#include <delay.h>

unsigned char toc_do = 0;
bit hoan_thanh = 0;

void hien_thi_giat() {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("Che do: dang giat");

    lcd_gotoxy(0,1);
    lcd_putsf("Toc do: ");
    lcd_putchar((toc_do/10) + '0');
    lcd_putchar((toc_do%10) + '0');
    lcd_putsf("%");
}

void hien_thi_vat_cao() {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("Vat toc do cao");
}

void hien_thi_hoan_thanh() {
    lcd_clear();
    lcd_gotoxy(0,0);
    lcd_putsf("Hoan thanh chu trinh");
}

void main() {
    lcd_init(16);

    while (1) {
        if (!hoan_thanh) {
            if (toc_do < 100) {
                hien_thi_giat();
                toc_do += 20;
                delay_ms(1000);
            } else {
                hien_thi_vat_cao();
                delay_ms(2000);
                hien_thi_hoan_thanh();
                hoan_thanh = 1;
            }
        }
    }
}
