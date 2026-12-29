#include "../include/function_names.h"
#include "../include/common.h"
typedef unsigned short wc;
struct Quad { int v[4]; };
struct Sub { char d[0x18]; };
struct Item {
    char pad0[0x18];
    struct Quad q18;
    int x28;
    char pad2c[4];
    float x30, x34, x38, x3c;
    struct Sub sub;
    int x58;
    unsigned short x5c, x5e;
    unsigned char x60, x61, x62;
    unsigned short x64, x66, x68, x6a;
    int x6c, x70;
    float x74, x78, x7c;
    s64 x80, x88;
    char *s90;
    char *s94;
    char *s98;
    wc *w9c;
    wc *wa0;
};

extern void FUN_003297d0(struct Sub *, const struct Sub *);
extern int lib_strlen(const char *);
extern int FUN_00148758(const wc *);
extern void *FUN_0017c7a0(int);
extern char *lib_strcpy(char *, const char *);
extern wc *FUN_001485d0(wc *, const wc *);

void FUN_0033dad0(struct Item *d, const struct Item *s)
{
    d->x30 = s->x30;
    d->x38 = s->x38;
    d->x34 = s->x34;
    d->x3c = s->x3c;
    d->x6c = s->x6c;
    d->x70 = s->x70;
    d->x28 = s->x28;
    d->q18 = s->q18;
    d->x58 = s->x58;
    d->x5c = s->x5c;
    d->x5e = s->x5e;
    d->x62 = s->x62;
    d->x64 = s->x64;
    d->x66 = s->x66;
    d->x68 = s->x68;
    d->x6a = s->x6a;
    d->x80 = s->x80;
    d->x88 = s->x88;
    d->x74 = s->x74;
    d->x78 = s->x78;
    FUN_003297d0(&d->sub, &s->sub);
    d->s90 = 0;
    d->x7c = -1.0f;
    d->s94 = 0;
    d->w9c = 0;
    d->s98 = 0;
    d->wa0 = 0;
    d->x60 = 0;
    d->x61 = 0;
    if (s->s90) {
        d->s90 = FUN_0017c7a0(lib_strlen(s->s90) + 1);
        lib_strcpy(d->s90, s->s90);
    }
    if (s->w9c) {
        d->w9c = FUN_0017c7a0((FUN_00148758(s->w9c) + 1) * 2);
        FUN_001485d0(d->w9c, s->w9c);
    }
    if (s->s94) {
        d->s94 = FUN_0017c7a0(lib_strlen(s->s94) + 1);
        lib_strcpy(d->s94, s->s94);
    }
    if (s->wa0) {
        d->wa0 = FUN_0017c7a0((FUN_00148758(s->wa0) + 1) * 2);
        FUN_001485d0(d->wa0, s->wa0);
    }
    if (s->s98) {
        d->s98 = FUN_0017c7a0(lib_strlen(s->s98) + 1);
        lib_strcpy(d->s98, s->s98);
    }
}
