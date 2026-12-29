#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Actor {
    char *vt;
    char pad4[0x780];
    s32 kind;
} Actor;
typedef struct Player {
    char pad0[0x6C];
    Actor *actor;
    char pad70[0x48];
} Player;
typedef struct Self {
    char *vt;
    char pad4[0x180];
    s32 f184;
    char pad188[8];
    s32 f190;
    s32 fired;
} Self;

extern Player D_006C2D60[];
extern f32 D_003FBC70;
extern char D_003E7DC8[];
extern char D_003E7E58[];

extern s64 actor_get_flags(void *);
extern f32 sqrtf(f32);          /* FUN_0036e610 */
extern s32 FUN_002cb710(f32);
extern f32 FUN_00166380(void);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, void *, s32 *, void *);
extern void FUN_00182110(Self *);
extern void *FUN_0017b380(s32);
extern void boss_PortalBall_construct(void *, V3 *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);

static inline void *vget(void *p, s32 off)
{
    Actor *o = (Actor *)p;
    VE *e = (VE *)(o->vt + off);
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vgetf(void *p, s32 off)
{
    Actor *o = (Actor *)p;
    VE *e = (VE *)(o->vt + off);
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline s32 lt(s32 a, s32 b) { return a < b; }

static inline Actor **slot(Player *first, s32 i)
{
    Actor **base = &first->actor;

    return (Actor **)(i * 0xB8 + (__SIZE_TYPE__)base);
}

/* Mina: fere os jogadores proximos e explode (nomes sao hipoteses). */
void FUN_002e0518(Self *self)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Actor **pp = slot(D_006C2D60, i);
        Actor *p = *pp;

        if (p && !(actor_get_flags(p) & 0x800000)) {
            V3 *a = (V3 *)vget(self, 8);
            V3 *b = (V3 *)vget(p, 8);
            V3 d;
            f32 len;

            v3_sub(&d, a, b);
            len = sqrtf(d.x * d.x + d.y * d.y);
            if (len < D_003FBC70 && FUN_002cb710(0.1f)) {
                if (self->f190) {
                    FUN_00163408(30.0f, 30.0f, p, 0, 0x20, 0, 0, 0, 0);
                } else {
                    f32 dmg = vgetf(vget(p, 0x148), 0x48);

                    dmg = dmg / FUN_00166380() + 10.0f;
                    FUN_00163408(dmg, dmg, p, 0, 0x20, 0, 0, 0, 0);
                    if (!self->f184) {
                        Actor *q = *pp;

                        if (q && (q->kind >= 6 || lt(q->kind, 3)) && !self->fired) {
                            void *fx;
                            void *s;
                            V3 pos;
                            V3 *ps;

                            FUN_00182110(self);
                            fx = FUN_0017b380(0x198);
                            {
                                V3 *v = (V3 *)vget(self, 8);

                                ps = &pos;
                                *ps = *v;
                            }
                            boss_PortalBall_construct(fx, ps);
                            self->fired = 1;
                            s = lump_get_entry(D_003E7DC8, D_003E7E58, 1);
                            *ps = *(V3 *)vget(self, 8);
                            FUN_001a4640(s, ps, 1.0f);
                        }
                    }
                }
            }
        }
    }
}
