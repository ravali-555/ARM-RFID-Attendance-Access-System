#include <LPC21xx.H>
typedef unsigned int u32;
typedef unsigned char u8;
///////// RTC /////////

struct RTC
{
    unsigned char sec;
    unsigned char min;
    unsigned char hr;
    unsigned char day;
    unsigned char date;
    unsigned char month;
    unsigned char year;
};

extern void set_RTC(void);
extern void receive_rtc(void);
//extern void print_rtc(u8 *rtc_str);
//extern void print_RTC(u8 *ptr, u8 *rtc_str);
void print_RTC(u8 *,u8 *);
void print_rtc(u8 *);

extern void delay_sec(unsigned int sec);
extern void delay_msec(unsigned int msec);
extern void delay_ms_can(unsigned int ms);

extern void lcd_data(unsigned char data);
extern void lcd_cmd(unsigned char cmd);
extern void lcd_init(void);
extern void lcd_string(char *ptr);
extern void lcd_cgram(void);  
     
extern unsigned char uart0_rx(void);
extern void uart0_tx(unsigned char data);  
extern void uart0_init(unsigned int baud);
extern void uart0_tx_string(u8 *ptr) ;
extern void uart0_integer(int num);
extern void uart0_float(float f);
extern void uart0_rx_string(u8 *p,u32 max_size);
extern void bcd_uart0(unsigned char value);

extern unsigned int adc_read(unsigned int ch_num);  
extern void adc_init(void);                  
extern int rfid_read(void);
extern int rfid_verify(u8 *s);

///////// INTERRUPT /////////
//extern void init_timer1_intr(void);
extern void init_ext_intr(void);
extern void init_uart0_intr(void);
extern volatile u8 card[13];
extern volatile u8 flag;

void config_vic_for_uart0(void);
void en_uart0_interrupt(void);



/////////  I2C /////////
extern void i2c_init(void);
extern void i2c_send(u8 sa,u8 mr,u8 data);
extern u8 i2c_receive(u8 sa,u8 mr);


