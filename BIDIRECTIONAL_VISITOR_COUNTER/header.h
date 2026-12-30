

#include <lpc21xx.h>
#include <string.h>

#define LCD (0xF << 2)   // P0.2 to P0.5
#define RS  (1 << 6)     // P0.6
#define E   (1 << 7)     // P0.7

void delay_ms(unsigned int ms);
void LCD_INIT(void);
void LCD_CMD(unsigned char c);
void LCD_DATA(unsigned char d);
void LCD_STRING(const char *p);
void LCD_INTEGER(int n);
void UART0_CONFIG(void);
void UART0_TX(unsigned char tx);
void UART0_STRING(const char *p);

void delay_ms(unsigned int ms)
{
    T0TCR = 0x02;          // Reset Timer 0
    T0PR  = 15000 - 1;     // 1 ms tick at 15 MHz PCLK
    T0TCR = 0x01;          // Enable Timer 0
    while (T0TC < ms);
    T0TCR = 0x00;          // Stop Timer 0
}

void LCD_CMD(unsigned char c)
{
    IOCLR0 = LCD;
    IOSET0 = (c & 0xF0) >> 2;
    IOCLR0 = RS;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;

    IOCLR0 = LCD;
    IOSET0 = (c & 0x0F) << 2;
    IOCLR0 = RS;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;
}

void LCD_DATA(unsigned char d)
{
    IOCLR0 = LCD;
    IOSET0 = (d & 0xF0) >> 2;
    IOSET0 = RS;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;

    IOCLR0 = LCD;
    IOSET0 = (d & 0x0F) << 2;
    IOSET0 = RS;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;
}

void LCD_INIT(void)
{
    IODIR0 |= LCD | RS | E;
    delay_ms(20);
    LCD_CMD(0x02);   // 4-bit mode initialization
    LCD_CMD(0x28);   // 4-bit, 2-line, 5x7 matrix
    LCD_CMD(0x0C);   // Display ON, cursor OFF
    LCD_CMD(0x06);   // Entry mode: auto-increment cursor
    LCD_CMD(0x01);   // Clear display
    delay_ms(2);
}

void LCD_STRING(const char *p)
{
    while (*p)
        LCD_DATA(*p++);
}

void LCD_INTEGER(int n)
{
    LCD_DATA((unsigned char)(n + '0'));
}

void UART0_CONFIG(void)
{
    PINSEL0 |= 0x05;   // P0.0 as TXD0, P0.1 as RXD0
    U0LCR = 0x83;      // 8-bit, 1 stop, no parity, DLAB = 1
    U0DLL = 0x61;      // 9600 baud at 15 MHz PCLK
    U0DLM = 0x00;
    U0LCR = 0x03;      // DLAB = 0
    U0IER = 0x01;      // Enable RX interrupt (RDA)
}

void UART0_TX(unsigned char tx)
{
    while (((U0LSR >> 5) & 1) == 0);
    U0THR = tx;
}

void UART0_STRING(const char *p)
{
    while (*p)
        UART0_TX(*p++);
}

