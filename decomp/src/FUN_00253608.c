/* Procura, de tempos em tempos, um jogador ao alcance do item. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct {
    struct VEnt *vt;
    u8 pad4[0x54];
    s32 sound;
    u8 pad5C[0xA0 - 0x5C];
    s32 delay;
} Self;
typedef struct { u8 pad0[0x6C]; Obj *obj; u8 pad70[0xB8 - 0x70]; } Player;

extern s32 D_003FABCC;
extern s32 D_003FABE0[2];
extern Player D_006C2D60[];

extern s32 FUN_00181f50(void *, s32);
extern void FUN_00253800(Self *);
extern void FUN_002538f0(Self *);
extern void FUN_00182110(Self *);
extern f32 sqrtf(f32);

typedef V3 *(*PosFn)(void *);
typedef f32 (*FltFn)(void *);
typedef s32 (*TouchFn)(void *, void *);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))

static inline f32 dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

void ActionProp_v23(Self *self)
{
    s32 i;

    self->sound = FUN_00181f50(self, 600);
    if (self->sound == 0)
        return;
    FUN_00253800(self);
    FUN_002538f0(self);
    if (--self->delay >= 0)
        return;
    for (i = 0; i < D_003FABCC; i++) {
        Obj *o = D_006C2D60[D_003FABE0[i]].obj;
        V3 *a = VCALL(PosFn, o, 1);
        V3 *b = VCALL(PosFn, self, 1);
        f32 d = dist(a, b);
        f32 r = VCALL(FltFn, self, 5);

        r += VCALL(FltFn, o, 5);
        if (d < r && ((TouchFn)self->vt[45].fn)((char *)self + self->vt[45].delta, o)) {
            FUN_00182110(self);
            break;
        }
    }
}
