#include "../include/function_names.h"
struct Anim {
    float *x0;
    float *x4;
    float *x8;
    float *xC;
    float *x10;
    float *x14;
    char *name;
};

extern void *FUN_0017c778(int);
extern void *FUN_0017c7a0(int);
extern int lib_strlen(const char *);
extern char *lib_strcpy(char *, const char *);

void FUN_0033b0f8(struct Anim *d, const struct Anim *s)
{
    if (s->x0) {
        d->x0 = FUN_0017c778(4);
        *d->x0 = *s->x0;
    } else {
        d->x0 = 0;
    }
    if (s->x4) {
        d->x4 = FUN_0017c778(4);
        *d->x4 = *s->x4;
    } else {
        d->x4 = 0;
    }
    if (s->x8) {
        d->x8 = FUN_0017c778(4);
        *d->x8 = *s->x8;
    } else {
        d->x8 = 0;
    }
    if (s->xC) {
        d->xC = FUN_0017c778(4);
        *d->xC = *s->xC;
    } else {
        d->xC = 0;
    }
    if (s->x10) {
        d->x10 = FUN_0017c778(4);
        *d->x10 = *s->x10;
    } else {
        d->x10 = 0;
    }
    if (s->x14) {
        d->x14 = FUN_0017c778(4);
        *d->x14 = *s->x14;
    } else {
        d->x14 = 0;
    }
    if (s->name) {
        d->name = FUN_0017c7a0(lib_strlen(s->name) + 1);
        lib_strcpy(d->name, s->name);
    } else {
        d->name = 0;
    }
}
