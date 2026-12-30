#include "header.h"
#include <string.h>

#define inc   14
#define dec   15
#define fan   (1 << 18)
#define light (1 << 19)
#define buz   (1 << 20)

volatile int c = 0;
volatile int reset_flag = 1;
volatile int cmd_ready = 0;
volatile unsigned char i = 0;
volatile char a[16];

void EINT0_RESET(void) __irq
{
    EXTINT = (1 << 0);        // Clear EINT0 flag
    c = 0;
    IOCLR0 = fan | light;     // Turn off fan and light
    IOSET0 = buz;             // Turn off buzzer (active-low)
    reset_flag = 1;
    VICVectAddr = 0;
}

void UART_RX(void) __irq
{
    unsigned char temp = U0IIR;
    if (((temp & 0x0E) == 0x04) || ((temp & 0x0E) == 0x0C))
    {
        while (U0LSR & 1)
        {
            char byte = U0RBR;
            if (!cmd_ready)
            {
                if (byte == '\r' || byte == '\n')
                {
                    if (i > 0)
                    {
                        a[i] = '\0';
                        i = 0;
                        cmd_ready = 1;
                    }
                }
                else if (i < 15)
                {
                    a[i++] = byte;
                }
            }
        }
    }
    VICVectAddr = 0;
}

int main(void)
{
    int prev_c = -1;
    char cmd_buf[16];

    const char c1[]   = "COUNT";
    const char fon[]  = "FAN ON";
    const char foff[] = "FAN OFF";
    const char lon[]  = "LIGHT ON";
    const char loff[] = "LIGHT OFF";

    /* Configure P0.16 as EINT0 */
    PINSEL1 |= 0x01;

    /* EINT0 on VIC slot 0, falling-edge triggered */
    VICVectCntl0 = (1 << 5) | 14;
    VICVectAddr0 = (unsigned long)EINT0_RESET;
    EXTMODE  = 1;     // Edge-sensitive
    EXTPOLAR = 0;     // Falling edge

    /* UART0 on VIC slot 1 */
    VICVectCntl1 = (1 << 5) | 6;
    VICVectAddr1 = (unsigned long)UART_RX;
    VICIntEnable = (1 << 14) | (1 << 6);

    LCD_INIT();
    UART0_CONFIG();

    IODIR0 |= fan | light | buz;
    IOCLR0 = fan | light;
    IOSET0 = buz;     // Buzzer OFF (active-low)

    LCD_CMD(0x80);
    LCD_STRING("SMART HOUSE");
    delay_ms(2000);
    LCD_CMD(0x01);
    LCD_CMD(0x80);
    LCD_STRING("People Count:");

    while (1)
    {
        if (reset_flag == 1)
        {
            reset_flag = 0;
            LCD_CMD(0xC0);
            LCD_STRING("         ");
            prev_c = -1;   // Force count redraw
        }

        if (c != prev_c)
        {
            prev_c = c;
            LCD_CMD(0x8D);
            LCD_INTEGER(c);
        }

        if (cmd_ready)
        {
            strcpy(cmd_buf, (const char *)a);
            a[0] = '\0';
            cmd_ready = 0;

            if (strcmp(cmd_buf, c1) == 0)
            {
                UART0_TX((unsigned char)(c + '0'));
                UART0_STRING("\r\n");
            }
            else if (strcmp(cmd_buf, fon) == 0)
            {
                IOSET0 = fan;
                UART0_STRING("FAN ON\r\n");
            }
            else if (strcmp(cmd_buf, foff) == 0)
            {
                IOCLR0 = fan;
                UART0_STRING("FAN OFF\r\n");
            }
            else if (strcmp(cmd_buf, lon) == 0)
            {
                IOSET0 = light;
                UART0_STRING("LIGHT ON\r\n");
            }
            else if (strcmp(cmd_buf, loff) == 0)
            {
                IOCLR0 = light;
                UART0_STRING("LIGHT OFF\r\n");
            }
        }

        if (((IOPIN0 >> inc) & 1) == 0)
        {
            delay_ms(200);   // Debounce
            if (((IOPIN0 >> inc) & 1) == 0 && c < 5)
            {
                c++;
                if (c == 1)
                    IOSET0 = light | fan | buz;

                LCD_CMD(0x8D);
                LCD_INTEGER(c);
                prev_c = c;

                if (c == 5)
                {
                    LCD_CMD(0xC0);
                    LCD_STRING("Room Full");
                    UART0_STRING("Room Full\r\n");
                    IOCLR0 = buz;     // Buzzer ON
                    delay_ms(3000);
                    IOSET0 = buz;     // Buzzer OFF
                }
            }
			delay_ms(3000);
            while (((IOPIN0 >> inc) & 1) == 0);
        }

        if (((IOPIN0 >> dec) & 1) == 0)
        {
            delay_ms(200);   // Debounce
            if (((IOPIN0 >> dec) & 1) == 0 && c > 0)
            {
                c--;
                if (c == 0)
                    IOCLR0 = light | fan;

                LCD_CMD(0x8D);
                LCD_INTEGER(c);
                prev_c = c;
                LCD_CMD(0xC0);
                LCD_STRING("         ");
            }
				delay_ms(3000);
            while (((IOPIN0 >> dec) & 1) == 0);
        }
    }
}
