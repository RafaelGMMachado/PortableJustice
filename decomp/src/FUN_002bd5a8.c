#include "../include/function_names.h"
typedef short s16;
typedef int s32;

typedef struct Track {
    s32 pad0;
    s32 limit;
    s32 pad8;
    s32 value;
    s16 pad10;
    s16 pos;
} Track;

typedef struct Self {
    char pad0[0x2C];
    Track a;
    Track b;
    s32 dir;
    s16 pad58;
    s16 count;
} Self;

extern void FUN_0019d0c0(Track *, Track *);

static inline s32 done(Track *t)
{
    return t->limit == 0x7FFFFFFF && t->value == 0;
}

static inline void load(Track *t, Track *src)
{
    FUN_0019d0c0(t, src);
    t->value = src->value;
    t->pos = 0;
}

/* Carrega a nova trilha no primeiro canal livre (A se ja terminou, senao B). */
void StandardBehaviorThread_v4(Self *self, Track *src)
{
    if (done(&self->a)) {
        load(&self->a, src);
        if (done(&self->a)) {
            self->dir = -1;
        } else {
            self->dir = 1;
        }
        self->count = 0;
    } else {
        load(&self->b, src);
    }
}
