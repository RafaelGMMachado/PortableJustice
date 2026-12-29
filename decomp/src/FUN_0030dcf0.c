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
extern f32 D_003F9DB0[2];
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_00108660(void *, s32, f32);
extern void FUN_0030d188(Obj *, s32, f32, f32, f32, f32, f32);
#ifdef __mips__
extern void FUN_00122e68(void *, s32, s32, s32, s32, f32, s32, s32, s32, f32, f32, s32);
#else
extern void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#endif

typedef Obj *(*GetFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Obj *o) { Obj *a = GET(o, 36); return GET(a, 8); }
static inline Obj *pos(Obj *o) { Obj *p = part(o); return GET(p, 11); }

/* Efeito com ate dois ciclos de som e particulas num quadro fixo (nomes sao hipoteses). */
s32 WMLeaderStateAttack_TailFlickAttack_v4(Self *self, Obj *actor)
{
    if (self->voice != 0) {
        if (FUN_00108860(pos(actor), self->key, self->voice, 1) == 0) {
            FUN_0030d188(actor, 0x10000000, 0.0f, 200.0f, 20.0f, 45.0f, 300.0f);
            if (self->n < 2) {
                f32 t = D_003F9DB0[self->n];
                self->n++;
                self->voice = FUN_00108660(self->key, 3, t);
            } else {
                self->voice = 0;
            }
        }
    }
    if (D_003F736C == self->until - 0x39) {
#ifdef __mips__
        FUN_00122e68(actor, 0x23, 3, 9, 125, 0.05f, 200, 200, 200, 0.1f, 0.0f, 4);
#else
        FUN_00122e68(actor, 0x23, 3, 9, 125, 200, 200, 200, 0.05f, 0.1f, 0.0f, 4);
#endif
#ifdef __mips__
        FUN_00122e68(actor, 0x23, 9, 7, 125, 0.05f, 200, 200, 200, 0.1f, 0.0f, 4);
#else
        FUN_00122e68(actor, 0x23, 9, 7, 125, 200, 200, 200, 0.05f, 0.1f, 0.0f, 4);
#endif
#ifdef __mips__
        FUN_00122e68(actor, 0x23, 7, 4, 125, 0.05f, 200, 200, 200, 0.1f, 0.0f, 4);
#else
        FUN_00122e68(actor, 0x23, 7, 4, 125, 200, 200, 200, 0.05f, 0.1f, 0.0f, 4);
#endif
    }
    return D_003F736C < self->until - 6;
}
