#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((s32 (*)(void *))e->f)((char *)o + e->d); }

typedef struct Player {
    s32 hero;
    char p4[0x68];
    void *actor;        /* 0x6C */
    char p70[0x48];
} Player;

extern Player D_006C2D60[];
extern void *D_003FABF8;
extern void FUN_0019d198(void *, void *, s32);
extern char *FUN_0019d240(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_0010a340(void *, char *, V3 *, s32, void *);

/* Comando de script: dispara um efeito com nome acima e atras do jogador 0. */
s32 FUN_00100910(void *state, s32 *args)
{
    char name[0x110];
    V3 p;
    V3 d;
    V3 t;

    FUN_0019d198(name, state, args[1]);
    p = *(V3 *)vptr(D_006C2D60[0].actor, 8);
    p.z += 300.0f;
    {
        f32 s = FUN_00142c98(vint(D_006C2D60[0].actor, 0x18));
        f32 c = FUN_00142d50(vint(D_006C2D60[0].actor, 0x18));

        v3_set(&t, s, c, 0.0f);
        v3_mul(&d, &t, 300.0f);
        v3_sub(&p, &p, &d);
    }
    {
        char *n = FUN_0019d240(name);
        s32 a = vint(D_006C2D60[0].actor, 0x18);

        FUN_0010a340(D_003FABF8, n, &p, a, 0);
    }
    return 0;
}
