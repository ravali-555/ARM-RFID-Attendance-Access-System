#include <LPC21xx.H>
#include "header.h"

struct RTC r;

void set_RTC(void)
{
    i2c_send(0xD0,0x00,0x00); // sec
    i2c_send(0xD0,0x01,0x03); // min
    i2c_send(0xD0,0x02,0x20); // hr
    i2c_send(0xD0,0x03,0x05); // day
    i2c_send(0xD0,0x04,0x17); // date
    i2c_send(0xD0,0x05,0x12); // month
    i2c_send(0xD0,0x06,0x26); // year
}

void receive_rtc(void)
{
    r.sec = i2c_receive(0xD1,0x00);
    r.min = i2c_receive(0xD1,0x01);
    r.hr = i2c_receive(0xD1,0x02);
    r.day = i2c_receive(0xD1,0x03);
    r.date = i2c_receive(0xD1,0x04);
    r.month = i2c_receive(0xD1,0x05);
    r.year = i2c_receive(0xD1,0x06);
}

void print_RTC(u8 *ptr,u8 *rtc_str)
{
    u8 sec,min,hr,day,date,month,year;
    int i;

    char *days[]={"","SUNDAY","MONDAY",
                  "TUESDAY","WEDNESDAY",
                  "THURSDAY","FRIDAY",
                  "SATURDAY"};

    sec = ptr[0];
    min = ptr[1];
    hr = ptr[2];
    day = ptr[3];
    date = ptr[4];
    month = ptr[5];
    year = ptr[6];

    // Date conversion

    rtc_str[0] = date/0x10+48;
    rtc_str[1] = date%0x10+48;
    rtc_str[2] = '/';

    rtc_str[3] = month/0x10+48;
    rtc_str[4] = month%0x10+48;
    rtc_str[5] = '/';

    rtc_str[6] = '2';
    rtc_str[7] = '0';

    rtc_str[8] = year/0x10+48;
    rtc_str[9] = year%0x10+48;

    rtc_str[10] = ' ';

    // Time conversion

    rtc_str[11] = hr/0x10+48;
    rtc_str[12] = hr%0x10+48;
    rtc_str[13] = ':';

    rtc_str[14] = min/0x10+48;
    rtc_str[15] = min%0x10+48;
    rtc_str[16] = ':';

    rtc_str[17] = sec/0x10+48;
    rtc_str[18] = sec%0x10+48;

    // Day conversion

    rtc_str[19] = ' ';

    if(day>=1 && day<=7)
    {
        for(i=0;days[day][i]!='\0';i++)
            rtc_str[20+i] = days[day][i];

        rtc_str[20+i] = '\0';
    }
    else
    {
        rtc_str[19] = '\0';
    }
}

void print_rtc(u8 *rtc_str)
{
    u8 rc[7];

    receive_rtc();

    rc[0] = r.sec;
    rc[1] = r.min;
    rc[2] = r.hr;
    rc[3] = r.day;
    rc[4] = r.date;
    rc[5] = r.month;
    rc[6] = r.year;

    print_RTC(rc,rtc_str);
}