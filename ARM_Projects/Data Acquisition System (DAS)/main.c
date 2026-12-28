#include "header.h"

volatile u32 flag = 0;

void timer1_interrupt_handler(void) __irq
{
    flag = 1;

    if (flag == 1)
        IOCLR0 = 1 << 16;
    else
        IOSET0 = 1 << 16;

    T1IR = 1;
    VICVectAddr = 0;
}

int main()
{
    unsigned int adc_val, sample[20], sum = 0, i, flame, vibration;
    unsigned int h, m, s, dd, mm, yy,LDR,POT;
    float vout, Temperature;

    uart0_init(9600);
    lcd_init();
    adc_init();
    timer_interrupt();
    spi0_init();
    i2c_init();
    rtc_init();

    IODIR0 = 7 << 17 | 1 << 16;
    IOSET0 = 7 << 17 | 1 << 16;

    uart0_string("testing\r\n");

    while (1)
    {
        if (flag == 1)
        {
            uart0_string("***************************\r\n");
            flag = 0;

            ///////////////////// TEMP SENSOR //////////////////////////////////
            sum = 0;

            for (i = 0; i < 20; i++)
            {
            adc_val = adc_read(0);
            vout = (adc_val * 3.3) / 1023;
            sample[i] = (vout) / 0.01;
            sum = sum + sample[i];
        }
            Temperature = sum / 20;

            if (Temperature <= 40)
            {
               /* lcd_cmd(0x80);
                lcd_data(0);
                lcd_float(Temperature);
                lcd_cmd(0xc0);
                lcd_string("STATUS : SAFE");
               */
                uart0_string("TEMPERATURE :");
                uart0_float(Temperature);
                uart0_string("\r\n");
                uart0_string("SYSTEM STATUS : SAFE\r\n");
            }
            else if (Temperature > 40)
            {
                
                /*lcd_cmd(0x80);
                lcd_data(0);
                lcd_float(Temperature);
                lcd_cmd(0xc0);
                lcd_string("STATUS : DANGER");
                */

                uart0_string("TEMPERATURE :");
                uart0_float(Temperature);
                uart0_string("\r\n");
                uart0_string("STATUS : DANGER\r\n");
            }

            ////////////////////////////////////////////////////////////////////

            //////////////////////////// LDR SENSOR ///////////////////////////

            adc_val = mcp3204_adc_read(2);
            vout = (adc_val * 100) / 4095;
            LDR = vout;

            if (LDR == 0)
            {
                
                /*lcd_cmd(0x80);
                lcd_string("LIGHT : HIGH");
                lcd_cmd(0xc0);
                lcd_string("STATUS :BRIGHT");
                */
                uart0_string("LDR :");
                uart0_integer(LDR);
                uart0_tx('%');
                uart0_string("\r\n");
                uart0_string("LIGHT LEVEL : HIGH\r\n");
            }

            if (LDR > 0 && LDR <= 50)
            {
                
                /*lcd_cmd(0x80);
                lcd_string("LIGHT : DIM");
                lcd_cmd(0xc0);
                lcd_string("STATUS :NORMAL");
                */
                uart0_string("LDR :");
                uart0_integer(LDR);
                uart0_tx('%');
                uart0_string("\r\n");
                uart0_string("LIGHT LEVEL : NORMAL\r\n");
            }

            if (LDR > 50 && LDR <= 100)
            {
                /*
                lcd_cmd(0x80);
                lcd_string("LIGHT : DARK");
                lcd_cmd(0xc0);
                lcd_string("STATUS :LOW");
                */
                uart0_string("LDR :");
                uart0_integer(LDR);
                uart0_tx('%');
                uart0_string("\r\n");
                uart0_string("LIGHT LEVEL : DARK\r\n");
            }

            ///////////////////////////////////////////////////////////////////////////////////

            /////////////////////////// FLAME SENSOR //////////////////////////////////////////

            flame = (IOPIN0 >> 20) & 1;

            if (flame != 0)
            {
                /*
                lcd_cmd(0xC0);
                lcd_string("STATUS : SAFE");
                IOSET0 = 1 << 19;
                IOCLR0 = 1 << 17;
                */
                uart0_string("FLAME SENSOR : NO FIRE\r\n");
                uart0_string("MACHINE STATUS : SAFE\r\n");
                uart0_string("LED STATUS : GREEN LED ON\r\n");
            }
            else
            {
                /*
                lcd_cmd(0xC0);
                lcd_string("STATUS : DANGER");
                IOCLR0 = 1 << 19;
                IOSET0 = 1 << 17;
                */
                uart0_string("FLAME SENSOR : FIRE DETECTED\r\n");
                uart0_string("MACHINE STATUS : DANGER\r\n");
                uart0_string("LED STATUS : RED LED ON\r\n");
            }

            /////////////////////////////////////////////////////////////////////////////////

            /////////////////// VIBRATION SENSOR ////////////////////////////////////////////

            vibration = (IOPIN0 >> 22) & 1;

            if (vibration == 0)
            {
                /*
                lcd_cmd(0xC0);
                lcd_string("STATUS : NOT DETECTED");
                */
                IOSET0 = 1 << 19;
                IOCLR0 = 1 << 17;

                uart0_string("VIBRATION SENSOR : VIBRATION NOT DETECTED\r\n");
                uart0_string("MACHINE STATUS : SAFE\r\n");
                uart0_string("LED STATUS : GREEN LED ON\r\n");
            }
            else
            {
                /*
                lcd_cmd(0xC0);
                lcd_string("STATUS : DETECTED");
                */
                IOCLR0 = 1 << 19;
                IOSET0 = 1 << 17;

                uart0_string("VIBRATION SENSOR : VIBRATION DETECTED\r\n");
                uart0_string("MACHINE STATUS : DANGER\r\n");
                uart0_string("LED STATUS : RED LED ON\r\n");
            }

            /////////////////////////////////////////////////////////////////////////////////
            /////////////////////////////// POTENTIOMETER /////////////////////////////////

            adc_val = mcp3204_adc_read(0);
            vout = (adc_val * 100) / 1023;
            POT = vout;

            if (POT <= 30)
            {
                /*
                lcd_cmd(0x80);
                lcd_string("POT :");
                lcd_float(POT);
                lcd_cmd(0xc0);
                lcd_string("STATUS : LOW");
                */
                uart0_string("POT :");
                uart0_integer(POT);
                uart0_tx('%');
                uart0_string("\r\n");
                uart0_string("SYSTEM STATUS : LOW VOLTAGE\r\n");
            }
            else if (POT > 40)
            {
                /*
                lcd_cmd(0x80);
                lcd_string("POT :");
                lcd_float(POT);
                lcd_cmd(0xc0);
                lcd_string("STATUS : HIGH");
                */
                uart0_string("POT :");
                uart0_integer(POT);
                uart0_tx('%');
                uart0_string("\r\n");
                uart0_string("STATUS : HIGH VOLTAGE\r\n");
            }

            ////////////////////////////////////////////////////////////////////////
           
            ///////////////////////////////   RTC   ////////////////////////////////

            h = i2c_receive(0xD1, 0x2);
            m = i2c_receive(0xD1, 0x1);
            s = i2c_receive(0xD1, 0x0);

            h = h & 0x3f;
            m = m & 0x7f;
            s = s & 0x7f;

            uart0_tx((h / 0x10) + 48);
            uart0_tx((h % 0x10) + 48);
            uart0_tx(':');
            uart0_tx((m / 0x10) + 48);
            uart0_tx((m % 0x10) + 48);
            uart0_tx(':');
            uart0_tx((s / 0x10) + 48);
            uart0_tx((s % 0x10) + 48);
            uart0_string("\r\n");

            dd = i2c_receive(0xD1, 0x4);
            mm = i2c_receive(0xD1, 0x5);
            yy = i2c_receive(0xD1, 0x6);

            uart0_tx((dd / 0x10) + 48);
            uart0_tx((dd % 0x10) + 48);
            uart0_tx(':');
            uart0_tx((mm / 0x10) + 48);
            uart0_tx((mm % 0x10) + 48);
            uart0_tx(':');
            uart0_tx((yy / 0x10) + 48);
            uart0_tx((yy % 0x10) + 48);
            uart0_string("\r\n");

            lcd_cmd(0x80);
            lcd_data((h / 0x10) + 48);
            lcd_data((h % 0x10) + 48);
            lcd_data(':');
            lcd_data((m / 0x10) + 48);
            lcd_data((m % 0x10) + 48);
            lcd_data(':');
            lcd_data((s / 0x10) + 48);
            lcd_data((s % 0x10) + 48);

            lcd_cmd(0xc0);

            dd = i2c_receive(0xD1, 0x4);
            mm = i2c_receive(0xD1, 0x5);
            yy = i2c_receive(0xD1, 0x6);

            lcd_data((dd / 0x10) + 48);
            lcd_data((dd % 0x10) + 48);
            lcd_data(':');
            lcd_data((mm / 0x10) + 48);
            lcd_data((mm % 0x10) + 48);
            lcd_data(':');
            lcd_data((yy / 0x10) + 48);
            lcd_data((yy % 0x10) + 48);

            uart0_string("***************************\r\n");
        }
        ///////////////////////////////////////////////////////////////////////////
    }
}
