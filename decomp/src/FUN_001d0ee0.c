#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 d; s16 pad; void *f; };

typedef struct Obj { struct VEnt *vt; } Obj;

typedef struct Actor {
    struct VEnt *vt;
    char p4[0x3D8];
    s32 f3DC;
} Actor;

typedef struct Self {
    Actor *actor;       /* 0x00 */
    char p4[0x28];
    s8 count;           /* 0x2C */
    char p2D[2];
    s8 frame;           /* 0x2F */
    char p30[0x12];
    s8 f42;             /* 0x42 */
    char p43[2];
    s8 f45;             /* 0x45 */
    char p46[0xA];
    s8 f50;             /* 0x50 */
} Self;

typedef struct Rng { u32 seed; } Rng;
/* volatile e hipotese: sem ele o compilador antecipa a leitura de D_003F736C. */
extern volatile Rng D_003F727C;
extern volatile s32 D_003F736C;
extern s32 FUN_001ca4f0(Actor *);
extern Obj *handle_target(void *);

#define VCALL(o, i, T) (((T (*)(void *))(o)->vt[i].f)((char *)(o) + (o)->vt[i].d))

static inline f32 health(Actor *a)
{
    Obj *o = VCALL(a, 37, Obj *);
    Obj *h = handle_target(VCALL(o, 3, void *));
    return VCALL(h, 5, f32);
}

/* Escolhe o proximo quadro da animacao conforme o estado do ator (nomes sao hipoteses). */
void FUN_001d0ee0(Self *self)
{
    s32 r;
    s32 state;

    {
        u32 t = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
        asm("" : "=r"(t) : "0"(t));
        D_003F727C.seed = t;
    }
    r = (D_003F736C * 0x19660D + 0x3C6EF35F) & 0xFFFF;
    if (FUN_001ca4f0(self->actor) == 4) {
        self->frame = (self->frame + 1) % self->count + 1;
        return;
    }
    state = FUN_001ca4f0(self->actor);
    if (state == 1) {
        if (self->actor->f3DC == 0 && health(self->actor) > 70.0f) {
            self->frame = state;
        } else {
            self->frame = (self->frame + 1) % self->count + 1;
        }
    } else if (self->f42 == self->f50) {
        s8 n = self->count;

        if (self->f45 < n - 1) {
            self->frame = self->frame % n + 1;
        } else if (r < 0x7FFF) {
            self->frame = self->frame % n + 1;
        } else {
            self->frame = (self->frame + (n >> 1)) % n + 1;
        }
    } else if (self->f42 == 3) {
        self->frame = 2;
    } else {
        s32 n = self->count;

        if (self->f45 >= n - 1 && r >= 0x7FFF) {
            self->frame = (self->frame + 1) % n + 1;
        }
    }
}
