#include <lpc21xx.h>

#define u8  unsigned char
#define u32 unsigned int

extern void delay_sec(u32 sec);
extern void delay_ms(u32 ms);

extern void lcd_init(void);
extern void lcd_data(u32 data);
extern void lcd_cmd(u32 cmd);
extern void lcd_integer(int num);
extern void lcd_float(double f);
extern void lcd_string(char *ptr);
extern void lcd_cgram(void);

extern void uart0_init(u32 baud);
extern void uart0_tx(u32 data);
extern void uart0_string(const char *ptr);
extern u8 uart0_rx(void);
extern void uart0_integer(u32 num);
extern void uart0_float(double f);

extern void adc_init(void);
extern unsigned int adc_read(u32 ch_num);

extern void timer_interrupt(void);
extern void timer_interrupt_handler(void) __irq;

extern void spi0_init(void);
extern u8 spi0(u8 data);

extern u32 mcp3204_adc_read(u8 ch_num);

extern void i2c_send(u8 sa, u8 mr, u8 data);
extern u8 i2c_receive(u8 sa, u8 mr);
extern void i2c_init(void);

extern void rtc_init(void);

