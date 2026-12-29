/* FUN_003154b8: decisao de um inimigo: escolhe o alvo perto do ponto fixo e o ataque pela distancia (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct {
    VEnt *vt;
    char pad4[0x4A8 - 4];
    s32 f4A8;
    char pad4AC[0x4E8 - 0x4AC];
    s32 f4E8;
} Self;

struct Tab {
    char p0[0x6C];
    void *obj;
    char p70[0x48];
};

extern struct Tab D_006C2D60[];
extern V3 D_004D5838;
extern f32 D_003FBED4;
extern f32 D_003FBEDC;
extern f32 D_003FBEE0;
extern u32 D_003F7278;
asm(".extern D_003FBED4, 16");
asm(".extern D_003FBEDC, 16");

extern f32 sqrtf(f32);
extern void FUN_002ca790(Self *, s32, s32);
extern f32 FUN_002ca258(Self *);
extern s32 FUN_002cb948(Self *);
extern void FUN_00315868(Self *, s32);
extern void FUN_00313a08(Self *);
extern void FUN_00313fe8(Self *);
extern void FUN_00315158(Self *);
extern void FUN_00315480(Self *);
extern void FUN_002cc2f0(Self *);
extern void handle_set(void *, void *);

static inline void *vptr(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 dist2d(const V3 *a, void *o)
{
    V3 *p = (V3 *)vptr(o, 1);
    f32 dx = a->x - p->x;
    f32 dy = a->y - p->y;

    return sqrtf(dx * dx + dy * dy);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

void FUN_003154b8(Self *self)
{
    if (self->f4E8 != 0) {
        f32 d0 = dist2d(&D_004D5838, D_006C2D60[0].obj);
        f32 d1 = dist2d(&D_004D5838, D_006C2D60[1].obj);
        f32 d2 = dist2d(&D_004D5838, self);
        void *h = vptr(vptr(vptr(vptr(self, 36), 9), 6), 6);

        if (d2 < 302.0f) {
            FUN_002ca790(self, 3, 0);
            if (d0 < 302.0f)
                handle_set(h, D_006C2D60[0].obj);
            else if (d1 < 302.0f)
                handle_set(h, D_006C2D60[1].obj);
            else
                FUN_00313a08(self);
        } else {
            FUN_002ca790(self, 3, 0);
            if (302.0f < d0)
                handle_set(h, D_006C2D60[0].obj);
            else
                handle_set(h, D_006C2D60[1].obj);
            if (FUN_002ca258(self) <= D_003FBED4 && FUN_002cb948(self))
                FUN_00315868(self, -1);
        }
    } else {
        if (FUN_002cb948(self)) {
            f32 f = FUN_002ca258(self);

            if (f <= D_003FBED4)
                FUN_00315868(self, -1);
            else if (D_003FBEDC <= f && f <= D_003FBEE0) {
                if ((s32)(rnd() % 100) < 0x14 && self->f4A8 != 0)
                    FUN_00313fe8(self);
                else
                    FUN_00315158(self);
            } else
                FUN_00315480(self);
        } else
            FUN_002cc2f0(self);
    }
}
