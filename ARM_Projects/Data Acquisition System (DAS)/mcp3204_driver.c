#include "header.h"

#define CS0 (1 << 7)

u32 mcp3204_adc_read(u8 ch_num)
{
    unsigned char b, c;
    unsigned int result = 0;

    ch_num = ch_num << 6;

    IOCLR0 = CS0;

    spi0(0x06);
    b = spi0(ch_num);
    c = spi0(0x00);

    IOSET0 = CS0;

    b = b & 0x0F;
    result = (b << 8) | c;

    return result;
}
