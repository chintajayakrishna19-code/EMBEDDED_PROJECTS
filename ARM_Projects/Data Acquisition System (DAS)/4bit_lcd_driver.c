#include "header.h"

void lcd_data(u32 data)
{
    IOCLR1 = 0xFE << 16;
    IOSET1 = (data & 0xF0) << 16;
    IOSET1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;

    IOCLR1 = 0xFE << 16;
    IOSET1 = (data & 0x0F) << 20;
    IOSET1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;
}

void lcd_cmd(u32 cmd)
{
    IOCLR1 = 0xFE << 16;
    IOSET1 = (cmd & 0xF0) << 16;
    IOCLR1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;

    IOCLR1 = 0xFE << 16;
    IOSET1 = (cmd & 0x0F) << 20;
    IOCLR1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;
}

void lcd_init()
{
    IODIR1 |= 0xFE << 16;
    PINSEL2 |= 0x0;

    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0E);
    lcd_cmd(0x01);
}

void lcd_integer(int num)
{
    int a[10], i;

    if(num == 0)
    {
        lcd_data('0');
    }

    if(num < 0)
    {
        num = -num;
        lcd_data('-');
    }

    i = 0;

    while(num > 0)
    {
        a[i] = num % 10 + 48;
        num /= 10;
        i++;
    }

    for(i = i - 1; i >= 0; i--)
    {
        lcd_data(a[i]);
    }
}

void lcd_float(double f)
{
    int num;

    if(f < 0)
    {
        lcd_data('-');
        f = -f;
    }

    if(f == 0)
    {
        lcd_data('0');
        lcd_data('.');
        lcd_data('0');
        return;
    }

    num = f;
    lcd_integer(num);
    lcd_data('.');
    num = (f - num) * 1000000;
    lcd_integer(num);
}

void lcd_string(char *ptr)
{
    while(*ptr)
    {
        lcd_data(*ptr);
        ptr++;
    }
}

unsigned char t[8] ={0x04, 0x0a, 0x0a, 0x0a,0x0a, 0x0e, 0x0e, 0x04};

void lcd_cgram()
{
    int i;

    lcd_cmd(0x40);

    for(i = 0; i < 8; i++)
    {
        lcd_data(t[i]);
    }
}

unsigned char F[8] ={0x04, 0x0e, 0x0e, 0x15,0x1f, 0x1b, 0x0e, 0x04};

void lcd_cgram1()
{
    int i;

    lcd_cmd(0x48);

    for(i = 0; i < 8; i++)
    {
        lcd_data(F[i]);
    }
}

unsigned char v[8] ={0x0, 0x0a, 0x1b, 0x1b,0x1b, 0x1b, 0x0a, 0x0};

void lcd_cgram2()
{
    int i;

    lcd_cmd(0x56);

    for(i = 0; i < 8; i++)
    {
        lcd_data(v[i]);
    }
}
