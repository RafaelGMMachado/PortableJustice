/* FUN_0030aab8: escolhe o jogador-alvo e o proximo ponto da borda da arena para
 * onde andar (oito pontos, um por setor), mantendo-se longe do alvo (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
    char p4[0x3D8];
    s32 active;          /* 0x3DC */
} Obj;

typedef struct Player {
    char p0[0x6C];
    Obj *obj;            /* 0x6C */
    char p70[0x48];
} Player;

typedef struct Self {
    VEnt *vt;
    char p4[0x74];
    char mover[0x58];    /* 0x78 */
    s32 target;          /* 0xD0 */
} Self;

extern Player D_006C2D60[];

extern void *handle_target(s32 *);
extern void handle_set(s32 *, void *);
extern void StandardTarget_v5(void *, void *);
extern void StandardTarget_v7(void *, V3 *);
extern u32 actor_get_flags(void *);
extern f32 FUN_002ca018(Self *, s32);
extern s32 FUN_0030aa70(s32, s32);
extern f32 fabsf(f32);

static inline V3 *vpos(void *o)
{
    VEnt *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

#ifdef __mips__
static inline f32 absb(f32 x) { f32 r = x; __asm__("abs.s %0,%0" : "=f"(r) : "0"(r)); return r; }
#else
static inline f32 absb(f32 x) { return __builtin_fabsf(x); }
#endif
#define MENOR(x, y) (absb(x) > absb(y))
#define OCTANT(r, x, y) { \
        if ((x) < 0.0f) { \
            if ((y) < 0.0f) r = MENOR(x, y) ? 6 : 5; \
            else r = MENOR(x, y) ? 7 : 0; \
        } else { \
            if ((y) < 0.0f) r = MENOR(x, y) ? 3 : 4; \
            else r = MENOR(x, y) ? 2 : 1; \
        } }

#define ADDR(a, b) ((__SIZE_TYPE__)(a) + (__SIZE_TYPE__)(b))
static inline void v2sub(f32 *rx, f32 *ry, V3 *a, V3 *b) { *rx = a->x - b->x; *ry = a->y - b->y; }
void FUN_0030aab8(Self *self)
{
    struct { V3 c; s32 p0; V3 tp; s32 p1; V3 mp; s32 p2; V3 pts[8]; } l;
    V3 dest;
#define c l.c
#define tp l.tp
#define mp l.mp
#define pts l.pts

    V3 *q;

    StandardTarget_v5(self->mover, handle_target(&self->target));
    {
        f32 d0 = (actor_get_flags(D_006C2D60[0].obj) & 0x800000) ? 99999.0f : FUN_002ca018(self, 0);
        f32 d1 = (actor_get_flags(D_006C2D60[1].obj) & 0x800000) ? 99999.0f : FUN_002ca018(self, 1);

        if (D_006C2D60[0].obj->active)
            handle_set(&self->target, D_006C2D60[0].obj);
        else if (D_006C2D60[1].obj->active)
            handle_set(&self->target, D_006C2D60[1].obj);
        else if (d0 < d1)
            handle_set(&self->target, D_006C2D60[0].obj);
        else
            handle_set(&self->target, D_006C2D60[1].obj);
    }
    if (!self->target)
        return;
    if (actor_get_flags(handle_target(&self->target)) & 0x800000)
        handle_set(&self->target, 0);
    if (!self->target)
        return;
    {
        f32 tx, ty, mx, my;
        #define ZZ 0.0f
        f32 zz;
        s32 mine, theirs, step, idx, near, i;

        v3_set(&c, 0.0f, 720.0f, 0.0f);
        tp = *vpos(handle_target(&self->target));
        tx = tp.x - c.x;
        ty = tp.y - c.y;
        mp = *vpos(self);
        mx = mp.x - c.x;
        my = mp.y - c.y;
        zz = 0.0f;
        if (absb(mx) > 320.0f)
            return;
        if (absb(my) > 230.0f)
            return;
        
        q = pts;
        v3_set(q, c.x - 290.0f, c.y + 290.0f, ZZ); q++;
        v3_set(q, c.x + 290.0f, c.y + 290.0f, ZZ); q++;
        v3_set(q, c.x + 290.0f, c.y + 290.0f, ZZ); q++;
        v3_set(q, c.x + 290.0f, c.y - 290.0f, ZZ); q++;
        v3_set(q, c.x + 290.0f, c.y - 290.0f, ZZ); q++;
        v3_set(q, c.x - 290.0f, c.y - 290.0f, ZZ); q++;
        v3_set(q, c.x - 290.0f, c.y - 290.0f, ZZ); q++;
        v3_set(q, c.x - 290.0f, c.y + 290.0f, ZZ); q++;
        q = &dest;
        OCTANT(mine, mx, my);
        OCTANT(theirs, tx, ty);
        step = (mine & 1) == 0 ? 1 : -1;
        
        v3_set(&dest, 0.0f, 0.0f, 0.0f);
        near = 0;
        for (i = 0; i < 8; i++) {
            V3 p;
            V3 d;

            p = pts[i];
            v3_sub(&d, &p, &mp);
            if (d.x * d.x + d.y * d.y < 400.0f) {
                near = 1;
                break;
            }
        }
        if (near) {
            if (theirs == mine)
                return;
            if (theirs == FUN_0030aa70(mine + step, 8))
                return;
            if (theirs == FUN_0030aa70(mine - step, 8))
                return;
            if (theirs == FUN_0030aa70(mine - step * 2, 8))
                return;
            if (theirs == FUN_0030aa70(mine + step * 2, 8) || theirs == FUN_0030aa70(mine + (step * 2 + step), 8))
                idx = mine + step;
            else
                idx = mine - step * 2;
            dest = pts[FUN_0030aa70(idx, 8)];
        } else {
            if (theirs == mine)
                return;
            if (theirs == FUN_0030aa70(mine + step, 8))
                return;
            if (theirs == FUN_0030aa70(mine - step, 8))
                return;
            if (theirs == FUN_0030aa70(mine + step * 2, 8) || theirs == FUN_0030aa70(mine + (step * 2 + step), 8))
                dest = pts[FUN_0030aa70(mine + step, 8)];
            else
                dest = pts[mine];
        }
        StandardTarget_v5(self->mover, 0);
        StandardTarget_v7(self->mover, q);
    }
}
