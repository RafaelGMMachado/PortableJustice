#include "../include/function_names.h"
#include "../include/common.h"
struct Rec {
    int x0;
    unsigned short x4;
    char *s8;
    char *sC;
    char *s10;
    char *s14;
    s64 x18;
    unsigned short x20;
    unsigned short x22;
    unsigned char x24;
    unsigned char x25;
    int x28;
    int x2c;
};

extern int lib_strlen(const char *);
extern void *FUN_0017c7a0(int);
extern char *lib_strcpy(char *, const char *);

void FUN_00326a30(struct Rec *d, const struct Rec *s)
{
    d->x0 = s->x0;
    d->x4 = s->x4;
    if (s->s8) {
        d->s8 = FUN_0017c7a0(lib_strlen(s->s8) + 1);
        lib_strcpy(d->s8, s->s8);
    } else {
        d->s8 = 0;
    }
    if (s->sC) {
        d->sC = FUN_0017c7a0(lib_strlen(s->sC) + 1);
        lib_strcpy(d->sC, s->sC);
    } else {
        d->sC = 0;
    }
    if (s->s10) {
        d->s10 = FUN_0017c7a0(lib_strlen(s->s10) + 1);
        lib_strcpy(d->s10, s->s10);
    } else {
        d->s10 = 0;
    }
    if (s->s14) {
        d->s14 = FUN_0017c7a0(lib_strlen(s->s14) + 1);
        lib_strcpy(d->s14, s->s14);
    } else {
        d->s14 = 0;
    }
    d->x18 = s->x18;
    d->x20 = s->x20;
    d->x22 = s->x22;
    d->x24 = s->x24;
    d->x25 = s->x25;
    d->x28 = 0;
    d->x2c = 0;
}
