#include "header.h"

void timer_interrupt(void)
{
    T1PC = 0;
    T1PR = 15000000 - 1;
    T1MR0 = 5;
    T1MCR = 3;

    VICIntSelect = 0;
    VICVectCntl5 = (1 << 5) | 5;
    VICVectAddr5 = (u32)timer1_interrupt_handler;
    VICIntEnable = 1 << 5;

    T1TCR = 1;
}
