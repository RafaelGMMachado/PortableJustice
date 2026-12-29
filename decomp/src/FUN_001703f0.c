#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *f; } VEnt;
typedef struct { VEnt *vt; } Obj;

typedef struct {
    s32 last;
    f32 sec;
} Timer;

typedef struct Self {
    char pad000[0x52C];
    s32 id;
    char pad530[8];
    char name[0x118];
    Timer timer;
    s32 limit;
    char pad65C[4];
    void (*cb)(struct Self *);
    char pad664[4];
    s32 paused;
    s32 done;
} Self;

extern void HUDMessage_v10(Self *);
extern void FUN_003837c0(Timer *);
extern void debug_print(s32, const char *, ...);
extern void *level_script_get(void);
extern Obj *FUN_00380ef8(void *);
extern void FUN_0016ba78(Self *, f32);
typedef struct { s32 v; } Clock;
extern Clock D_003F736C;
extern char D_003CFD60[];

static inline s32 expired(Self *self)
{
    s32 r = 0;

    if (!self->done && (s32)self->timer.sec >= self->limit) {
        r = 1;
        self->done = r;
    }
    return r;
}

static inline void play(char *name)
{
    if (name) {
        Obj *m = FUN_00380ef8(level_script_get());
        VEnt *e = &m->vt[4];

        ((void (*)(void *, char *))e->f)((char *)m + e->d, name);
    }
}

void HUDTimerMessage_v10(Self *self)
{
    HUDMessage_v10(self);
    if (!self->paused) {
        Timer *t = &self->timer;

        t->sec += (f32)(D_003F736C.v - self->timer.last) * (1.0f / 60.0f);
        self->timer.last = D_003F736C.v;
        FUN_003837c0(t);
    }
    if (expired(self)) {
        debug_print(0x800000, D_003CFD60, self->id, D_003F736C.v);
        if (self->cb)
            self->cb(self);
        play(self->name);
        FUN_0016ba78(self, 0.8f);
    }
}
