#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VPos;
typedef struct { s16 delta; s16 index; void (*fn)(void *, V3 *, f32); } VPush;

typedef struct Slot {
    char pad0[0x6C];
    Obj *obj;           /* 0x6C */
    Obj *mgr;           /* 0x70 */
    char pad74[0x44];
} Slot;

extern Slot D_006C2D60[];
extern f32 D_003FBC78;
extern char D_003E7EB0[];
extern char D_003E7EC0[];
extern char D_003E7ED8[];

extern void FUN_001a5a88(char *, char *, s32, f32);
extern s32 FUN_002e1878(void *, s32, s32, s32);
extern void FUN_002e1a38(V3 *, void *, s32, s32);
extern void *FUN_0017b380(s32);
extern void DarkseidFireTower_construct(void *, V3 *, f32, f32, f32, f32);
extern s32 FUN_001ccca8(s32);
extern s64 actor_get_flags(void *);

static inline V3 *vpos(Obj *o, s32 off) {
    VPos *e = (VPos *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline s32 near2(const V3 *d, f32 r)
{
    return d->x * d->x + d->y * d->y < r * r;
}

/* Explode as células marcadas e empurra quem está perto. Nomes são hipóteses. */
void FUN_002e14d0(void *self, s32 arg)
{
    V3 pos;
    V3 d;
    V3 push;
    s32 col, row, p;

    FUN_001a5a88(D_003E7EB0, D_003E7EC0, 0, 1.0f);
    FUN_001a5a88(D_003E7EB0, D_003E7ED8, 0, 1.0f);
    for (col = 0; col < 8; col++) {
        for (row = 0; row < 11; row++) {
            if (FUN_002e1878(self, col, row, arg)) {
                FUN_002e1a38(&pos, self, col, row);
                DarkseidFireTower_construct(FUN_0017b380(0x90), &pos, 0.25f, 0.5f, 5.0f, 0.5f);
                for (p = 0; p < 2; p++) {
                    if (FUN_001ccca8(p)) {
                        Obj *o = D_006C2D60[p].obj;

                        if (o && !(actor_get_flags(o) & 0x800000)) {
                            v3_sub(&d, vpos(o, 8), &pos);
                            if (near2(&d, D_003FBC78)) {
                                Obj *h = (&D_006C2D60[p])->mgr;
                                VPush *e = (VPush *)(h->vt + 0x68);
                                char *t = (char *)h + e->delta;

                                v3_sub(&push, vpos(o, 8), &pos);
                                e->fn(t, &push, 0.5f);
                            }
                        }
                    }
                }
            }
        }
    }
}
