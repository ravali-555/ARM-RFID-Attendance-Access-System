#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>

#ifndef SERIAL_PORT
#define SERIAL_PORT "/dev/ttyUSB0"
#endif

#define USER_FILE "data.txt"
#define LOG_FILE "employ"

// Serial port initialization

static int setup_port(void)
{
    struct termios tty;
    int fd = open(SERIAL_PORT,O_RDWR);

    if(fd == -1)
    {
        perror("open " SERIAL_PORT);
        return -1;
    }

    if(tcgetattr(fd,&tty) != 0)
    {
        perror("tcgetattr");
        close(fd);
        return -1;
    }

    tty.c_cflag &= ~(PARENB | CSTOPB |
                     CSIZE | CRTSCTS);

    tty.c_cflag |= CS8 | CREAD | CLOCAL;

    tty.c_lflag &= ~(ICANON | ECHO |
                     ECHOE | ECHONL | ISIG);

    tty.c_iflag &= ~(IXON | IXOFF | IXANY |
                     IGNBRK | BRKINT | PARMRK |
                     ISTRIP | INLCR | IGNCR | ICRNL);

    tty.c_oflag &= ~OPOST;

    tty.c_cc[VTIME] = 0;
    tty.c_cc[VMIN] = 1;

    cfsetispeed(&tty,B9600);
    cfsetospeed(&tty,B9600);

    if(tcsetattr(fd,TCSANOW,&tty) != 0)
    {
        perror("tcsetattr");
        close(fd);
        return -1;
    }

    tcflush(fd,TCIFLUSH);

    return fd;
}


// Read RFID data from serial port

static int read_line(int fd,char *buf,size_t size)
{
    size_t len = 0;
    char ch;

    for(;;)
    {
        ssize_t n = read(fd,&ch,1);

        if(n < 0)
        {
            if(errno == EINTR)
                continue;

            perror("Read error");
            return 0;
        }

        if(n == 0)
            continue;

        if(ch == '\r' || ch == '\n')
        {
            if(len == 0)
                continue;

            buf[len] = '\0';
            return 1;
        }

        if(len < size-1)
        {
            buf[len++] = ch;
        }
        else
        {
            printf("Buffer overflow\n");
            len = 0;
        }
    }
}


// Search employee name from data.txt

static int find_name(const char *id,
                     char *name,size_t size)
{
    char line[150],key[20];
    int found = 0;

    FILE *fp = fopen(USER_FILE,"r");

    if(fp == NULL)
    {
        perror(USER_FILE);
        return -1;
    }

    while(!found && fgets(line,sizeof(line),fp))
    {
        if(sscanf(line,"%19s",key) != 1 ||
           strcmp(key,id) != 0)
        {
            continue;
        }

        char *p = line + strlen(key);

        p += strspn(p," \t");

        p[strcspn(p,"\r\n")] = '\0';

        if(strlen(p) < size)
        {
            strcpy(name,p);
            found = 1;
        }
    }

    fclose(fp);

    return found;
}


// Mark employee attendance

static void mark_attendance(const char *id,
                            const char *name,
                            const char *stamp)
{
    char line[200],key[20];

    char date[11],time[9],day[10];

    int count = 0;

    // Separate date, time and day

    if(sscanf(stamp,"%10s %8s %9s",
              date,time,day) != 3)
    {
        printf("Invalid date and time\n");
        return;
    }

    FILE *fp = fopen(LOG_FILE,"a+");

    if(fp == NULL)
    {
        perror(LOG_FILE);
        return;
    }

    rewind(fp);

    while(fgets(line,sizeof(line),fp))
    {
        char *p = strstr(line," ID ");

        if(p && sscanf(p+4,"%19s",key)==1 &&
           strcmp(key,id)==0)
        {
            count++;
        }
    }

    const char *status =
        (count % 2 == 0) ? "IN" : "OUT";

    fseek(fp,0,SEEK_END);

    // Store attendance in employ file

    fprintf(fp,"name=%-12s %-3s TIME %s %s %-9s ID %s\n",
            name,status,time,date,day,id);

    // Display attendance on Linux terminal

    printf("%-12s %-3s TIME %s %s %-9s ID %s\n",
           name,status,time,date,day,id);

    fclose(fp);
}


// Process received RFID record

static void process_record(const char *record)
{
    char id[13],stamp[100],name[100];

    // Ignore Flash Magic messages

    if(strcmp(record,"Invalid card")==0 ||
       strcmp(record,"Card is Invalid")==0 ||
       strcmp(record,"SCAN YOUR RFID CARD")==0)
    {
        return;
    }

    // Ignore malformed RFID records

    if(strlen(record)<13 ||
       strspn(record,"0123456789ABCDEF")!=12 ||
       record[12]!=' ')
    {
        return;
    }

    printf("Received RFID Data: %s\n",record);

    if(sscanf(record,"%12s %99[^\n]",
              id,stamp)!=2 || strlen(id)!=12)
    {
        return;
    }

    switch(find_name(id,name,sizeof(name)))
    {
        case 1:

            printf("Employee Name: %s\n",name);

            mark_attendance(id,name,stamp);

            break;

        case 0:

            printf("UNAUTHORISED CARD\n");

            break;
    }
}


// Main function

int main(void)
{
    char record[256];

    int fd = setup_port();

    if(fd == -1)
        return -1;

    printf("SCAN YOUR RFID CARD\n");

    while(read_line(fd,record,sizeof(record)))
    {
        process_record(record);
    }

    close(fd);

    return 0;
}
