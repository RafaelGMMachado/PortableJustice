/* FUN_00313a38: decisao de um inimigo: escolhe alvo perto do ponto fixo e o ataque pela distancia (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 pad; void *(*fn)(void *); } VFn;

typedef struct {
    char *vt;
    char pad4[0x4A8 - 4];
    s32 f4A8;
    char pad4AC[0x4E8 - 0x4AC];
    s32 f4E8;
} Self;

struct Tab { char p0[0x6C]; Obj *f6C; char p70[0x48]; };
extern struct Tab D_006C2D60[];
extern V3 D_004D5838;
extern f32 D_003FBED4;
extern f32 D_003FBEDC;
extern f32 D_003FBEE0;
extern u32 D_003F7278;

extern f32 sqrtf(f32);
extern void FUN_002caaf0(Self *, s32);
extern f32 FUN_002ca258(Self *);
extern void FUN_00315868(Self *, s32);
extern void FUN_00313fe8(Self *);
extern void FUN_00315158(Self *);
extern void FUN_00315480(Self *);
extern void handle_set(void *, void *);

static inline void *vcall(void *o, s32 off)
{
    VFn *e = (VFn *)(((Obj *)o)->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 dist2d(V3 *a, void *o)
{
    V3 *p = (V3 *)vcall(o, 8);
    f32 dx = a->x - p->x;
    f32 dy = a->y - p->y;

    return sqrtf(dx * dx + dy * dy);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

void FUN_00313a38(Self *self)
{
    f32 range;

    FUN_002caaf0(self, 3);
    range = FUN_002ca258(self);
    if (range <= D_003FBED4) {
        FUN_00315868(self, -1);
        return;
    }
    if (self->f4E8 != 0) {
        f32 d0 = dist2d(&D_004D5838, D_006C2D60[0].f6C);
        f32 d1 = dist2d(&D_004D5838, D_006C2D60[1].f6C);
        f32 d2 = dist2d(&D_004D5838, self);
        void *h = vcall(vcall(vcall(vcall(self, 0x120), 0x48), 0x30), 0x30);

        if (d2 < 302.0f) {
            if (d0 < 302.0f)
                handle_set(h, D_006C2D60[0].f6C);
            else if (d1 < 302.0f)
                handle_set(h, D_006C2D60[1].f6C);
            else
                return;
        }
    }
    if (D_003FBEDC <= range && range <= D_003FBEE0) {
        if ((s32)(rnd() % 100) < 40 && self->f4A8 != 0)
            FUN_00313fe8(self);
        else
            FUN_00315158(self);
    } else {
        FUN_00315480(self);
    }
}
