The program is written for the Keil C51 compiler and uses the register definitions in reg51.h.
#include <reg51.h>
/* LCD (4-bit mode): RS = P2.0, E = P2.1, D4-D7 = P2.4-P2.7 */
sbit LCD_RS = P2^0;
sbit LCD_EN = P2^1;
/* Status LEDs (active HIGH) */
sbit LED_GREEN  = P1^0;
sbit LED_YELLOW = P1^1;
sbit LED_RED    = P1^2;
/* Condition inputs (active LOW) */
sbit SW_CUR  = P3^0;
sbit SW_TEMP = P3^1;
sbit SW_VIB  = P3^2;
/* Buzzer driver (base of BC547 through 1k) */
sbit BUZZER = P3^3;
void delay_ms(unsigned int ms)
{
                unsigned int i, j;
                for (i = 0; i < ms; i++)
                                for (j = 0; j < 110; j++);
}
void lcd_nibble(unsigned char n)
{
                P2 = (P2 & 0x0F) | (n & 0xF0);   /* put nibble on P2.4-P2.7 */
                LCD_EN = 1;
                delay_ms(1);
                LCD_EN = 0;
                delay_ms(1);
}
void lcd_cmd(unsigned char cmd)
{
                LCD_RS = 0;
                lcd_nibble(cmd & 0xF0);
                lcd_nibble((cmd << 4) & 0xF0);
                delay_ms(2);
}
void lcd_data(unsigned char dat)
{
                LCD_RS = 1;
                lcd_nibble(dat & 0xF0);
                lcd_nibble((dat << 4) & 0xF0);
                delay_ms(2);
}
void lcd_string(char *s)
{
                while (*s) lcd_data(*s++);
}
void lcd_init(void)
{
                delay_ms(20);
                LCD_RS = 0;
                lcd_nibble(0x30); delay_ms(5);
                lcd_nibble(0x30); delay_ms(2);
                lcd_nibble(0x30); delay_ms(2);
                lcd_nibble(0x20);                /* switch to 4-bit mode */
                lcd_cmd(0x28);                   /* 2 lines, 5x8 font */
                lcd_cmd(0x0C);                   /* display on, cursor off */
                lcd_cmd(0x06);                   /* cursor moves right */
                lcd_cmd(0x01);                   /* clear display */
}
void show(char *line1, char *line2, unsigned char count)
{
                lcd_cmd(0x01);
                lcd_string(line1);
                lcd_cmd(0xC0);                   /* start of line 2 */
                lcd_string(line2);
                lcd_string(" F:");
                lcd_data('0' + count / 10);
                lcd_data('0' + count % 10);
}
void main(void)
{
                unsigned char key, last_key = 0xFF, count;
                P3 |= 0x07;                      /* inputs high before reading */
                BUZZER = 0;
                LED_GREEN = 0; LED_YELLOW = 0; LED_RED = 0;
                lcd_init();
                while (1)
                {
                                key = 0; count = 0;
                                if (SW_CUR  == 0) { key |= 1; count++; }
                                if (SW_TEMP == 0) { key |= 2; count++; }
                                if (SW_VIB  == 0) { key |= 4; count++; }
                                if (key != last_key)         /* update only on a change */
                                {
                                                last_key = key;
                                                LED_GREEN = 0; LED_YELLOW = 0; LED_RED = 0; BUZZER = 0;
                                                if (count == 0)
                                                {
                                                                LED_GREEN = 1;
                                                                show("ROBOT: NORMAL", "J3 OK", 0);
                                                }
                                                else
                                                {
                                                                if (key & 1)
                                                                                show("FAULT: JOINT 3", "CUR FAULT", count);
                                                                else if (key & 4)
                                                                                show("J3: WARNING", "VIB HIGH", count);
                                                                else
                                                                                show("J3: WARNING", "TEMP HIGH", count);
                                                                if ((key & 1) || count >= 2)
                                                                {
                                                                                LED_RED = 1;
                                                                                BUZZER = 1;
                                                                }
                                                                else
                                                                                LED_YELLOW = 1;
                                                }
                                }
                                delay_ms(100);
                }
}
