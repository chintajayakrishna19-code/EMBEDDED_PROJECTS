#include "header.h"

void uart0_init(u32 baud)
{
    int pclk, result = 0;

    if(VPBDIV == 0x0)
        pclk = 15000000;
    else if(VPBDIV == 0x1)
        pclk = 60000000;
    else if(VPBDIV == 0x2)
        pclk = 30000000;
    result = pclk / (16 * baud);
    PINSEL0 |= 0x5;
    U0LCR = 0x83;
    U0DLL = result & 0xFF;
    U0DLM = (result >> 8) & 0xFF;
    U0LCR = 0x03;
}

#define THRE ((U0LSR >> 5) & 1)

void uart0_tx(u32 data)
{
    while(THRE == 0);

    U0THR = data;
}

#define RDR (U0LSR & 1)

u8 uart0_rx(void)
{
    while(RDR == 0);

    return U0RBR;
}

void uart0_string(const char *ptr)
{
    while(*ptr)
    {
        uart0_tx(*ptr);
        ptr++;
    }
}

void uart0_integer(u32 num)
{
    int a[10], i;

    if(num == 0)
    {
        uart0_tx('0');
    }
    if(num < 0)
    {
        num = -num;
        uart0_tx('-');
    }
    
    i = 0;

    while(num > 0)
    {
        a[i] = num % 10 + 48;
        num /= 10;
        i++;
    }

    for(i--; i >= 0; i--)
    {
        uart0_tx(a[i]);
    }
}

void uart0_float(double f)
{
    int num;

    if(f < 0)
    {
        uart0_tx('-');
        f = -f;
    }

    if(f == 0)
    {
        uart0_string("0.0");
                return;
    }

    num = f;
    uart0_integer(num);
    uart0_tx('.');
    num = (f - num) * 1000000;
    uart0_integer(num);
}
