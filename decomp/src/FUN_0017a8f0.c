#include "../include/common.h"

/* Nomes sao hipoteses. */
typedef struct Time { u8 f0; u8 sec; u8 min; u8 hour; u8 month; u8 day; u16 year; } Time;
/* relogio do CD (sceCdCLOCK), campos em BCD */
typedef struct Clock { u8 stat; u8 sec; u8 min; u8 hour; u8 pad; u8 day; u8 month; u8 year; } Clock;
extern void FUN_00349bd8(Clock *c);

#define to_bcd(v) ((((v) / 10u) << 4) | ((v) % 10u))
#define from_bcd(v) (((v) >> 4) * 10 + ((v) & 0xF))

void FUN_0017a8f0(Time *t)
{
    Clock c;

    c.stat = 0;
    c.sec = to_bcd(t->sec);
    c.min = to_bcd(t->min);
    c.hour = to_bcd(t->hour);
    c.day = to_bcd(t->month);
    c.month = to_bcd(t->day);
    c.year = to_bcd(t->year % 100u);
    FUN_00349bd8(&c);
    t->sec = from_bcd(c.sec);
    t->min = from_bcd(c.min);
    t->hour = from_bcd(c.hour);
    t->day = from_bcd(c.month);
    t->month = from_bcd(c.day);
    t->year = from_bcd(c.year);
}
