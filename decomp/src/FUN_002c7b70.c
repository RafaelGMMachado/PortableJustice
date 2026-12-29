#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    char pad0[0x2C];
    char *name;
} Obj;
typedef struct Sub {
    char pad0[0xC];
    char *vt;
} Sub;
typedef struct Actor {
    char pad0[0x770];
    Sub *sub;
    char pad774[0x10];
    s32 kind;
    char pad788[4];
    s32 timer;
} Actor;
typedef struct Player {
    char pad0[0x6C];
    Actor *actor;
    char pad70[0x48];
} Player;
typedef struct Self {
    char pad0[0x48C];
    V3 pos;
    char pad498[0x40];
    s32 state4D8;
    s32 state4DC;
    s32 state4E0;
} Self;

extern Player D_006C2D60[];
extern char D_003E6D20[];
extern void *D_003FABF8;

extern f32 FUN_002ca018(Self *, s32);
extern s32 FUN_002ca3d0(Self *, s32);
extern void FUN_002c8a10(Self *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern s32 lib_strcasecmp(char *, char *);
extern u32 actor_get_flags(void *);
extern void FUN_0010e138(void *, Self *, s32, s32, s32, f32, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline Actor **slot(Player *first, s32 i)
{
    Actor **base = &first->actor;

    return (Actor **)(i * 0xB8 + (__SIZE_TYPE__)base);
}

static inline s32 ask(Sub *s, s32 v)
{
    VE *e = (VE *)(s->vt + 0x28);

    return ((s32 (*)(void *, s32))e->fn)((char *)s + e->delta, v);
}

/* Conta alvos ao redor e, se nao houver nenhum, avisa os jogadores (nomes sao hipoteses). */
void FUN_002c7b70(Self *self)
{
    if (self->state4D8 == 0) {
        f32 dist = FUN_002ca018(self, 3);
        s32 count = FUN_002ca3d0(self, 3);

        if (dist <= 120.0f && count < 40) {
            s64 mask = (s64)0xB002 << 22;
            V3 lo, hi, r;
            Obj *list[32];
            s32 i;
            s32 n = 0;

            FUN_00181bb8(&mask);
            v3_set(&hi, 5000.0f, 5000.0f, 5000.0f);
            v3_sub(&lo, &self->pos, &hi);
            v3_set(&r, 5000.0f, 5000.0f, 5000.0f);
            v3_add(&hi, &self->pos, &r);
            FUN_00182890(&lo, &hi, list, 0x20);
            FUN_00181bd0();
            for (i = 0; list[i]; i++) {
                if (!lib_strcasecmp(D_003E6D20, list[i]->name))
                    n++;
            }
            if (n == 0) {
                for (i = 0; i < 2; i++) {
                    Actor **pp = slot(D_006C2D60, i);

                    if (*pp && !(actor_get_flags(*pp) & 0x800000)) {
                        Actor *a = *pp;

                        if (a->kind == 0x11) {
                            if (ask(a->sub, 0))
                                a->timer = 0;
                        }
                    }
                }
                FUN_0010e138(D_003FABF8, self, -0x18, 0, 0, 400.0f, 6.5f);
                FUN_002c8a10(self);
            }
        }
    } else if (self->state4DC == 0) {
        if (FUN_002ca018(self, 3) <= 180.0f)
            FUN_002c8a10(self);
    } else if (self->state4E0 == 0) {
        if (FUN_002ca018(self, 3) <= 180.0f)
            FUN_002c8a10(self);
    }
}
