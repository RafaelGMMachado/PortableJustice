#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(void *); } VEnt;
typedef struct Ctrl { char *vt; } Ctrl;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Player {
    char pad0[0x6C];
    void *actor;
    Ctrl *ctrl;
    char pad74[0x44];
} Player;

extern Player D_006C2D60[];
extern u32 D_003F7278;
extern s32 FUN_001ccca8(s32);
extern void *FUN_002ca6c8(void *);

static inline V3 *pos_of(void *o)
{
    VEnt *e = (VEnt *)(*(char **)o + 8);
    return (V3 *)e->fn((char *)o + e->delta);
}

static inline void sub3(V3 *r, V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    r->x = x;
    r->y = y;
    r->z = z;
}

static inline V3 mk3(f32 x, f32 y, f32 z)
{
    V3 v;

    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

void FUN_002cc090(void *self, f32 f)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (FUN_001ccca8(i)) {
            Player *p = &D_006C2D60[i];
            void *actor = p->actor;

            if (actor) {
                Ctrl *c = p->ctrl;
                void *o = FUN_002ca6c8(self);

                if (o == actor) {
                    V3 *me = pos_of(self);
                    V3 d;
                    VEnt *e;

                    sub3(&d, pos_of(o), me);
                    if ((s32)(rnd() % 100) < 50)
                        d = mk3(d.y, -d.x, 0.0f);
                    else
                        d = mk3(-d.y, d.x, 0.0f);
                    e = (VEnt *)(c->vt + 0x68);
                    ((void (*)(void *, V3 *, f32))e->fn)((char *)c + e->delta, &d, f);
                }
            }
        }
    }
}
