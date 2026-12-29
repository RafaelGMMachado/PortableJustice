#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Self {
    s32 until;
    s32 f4;
    void *key;
    s32 voice;
    s32 n;
} Self;

extern s32 D_003F736C;
extern f32 D_003F9DA8[2];
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_00108660(void *, s32, f32);
extern void FUN_0030d188(Obj *, s32, f32, f32, f32, f32, f32);

typedef Obj *(*GetFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Obj *o) { Obj *a = GET(o, 36); return GET(a, 8); }
static inline Obj *pos(Obj *o) { Obj *p = part(o); return GET(p, 11); }

s32 WMLeaderStateAttack_SlashAttack_v4(Self *self, Obj *actor)
{
    if (self->voice != 0) {
        if (FUN_00108860(pos(actor), self->key, self->voice, 1) == 0) {
            FUN_0030d188(actor, 0x10000000, 0.0f, 100.0f, 60.0f, 60.0f, 375.0f);
            if (self->n < 2) {
                f32 t = D_003F9DA8[self->n];
                self->n++;
                self->voice = FUN_00108660(self->key, 3, t);
            } else {
                self->voice = 0;
            }
        }
    }
    return D_003F736C < self->until - 30;
}
