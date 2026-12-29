#include "../include/function_names.h"
#include "../include/common.h"

/* Fases do chefe: troca de falas conforme a vida e, nos quadros marcados, atinge os alvos de três grupos. */

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    VEnt *vt;
    char pad004[0x488 - 4];
    s32 i488;
    char pad48C[0x4A4 - 0x48C];
    s32 state;           /* 0x4A4 */
    char pad4A8[0x4CC - 0x4A8];
    s32 mood;            /* 0x4CC */
    const char *line;    /* 0x4D0 */
    char pad4D4[0x4DC - 0x4D4];
    s32 warned;          /* 0x4DC */
    char pad4E0[0x4EC - 0x4E0];
    s32 active;          /* 0x4EC */
    char pad4F0[0x4FC - 0x4F0];
    s32 said;            /* 0x4FC */
} Self;

typedef struct Ids {
    s32 v[3];
} Ids;

extern const Ids D_003E7B58;
extern const char D_003E7690[], D_003E7850[], D_003E7A58[], D_003E7A68[], D_003E7A78[], D_003E7A88[];
extern const char D_003E7A98[], D_003E7AA8[], D_003E7AB8[], D_003E7AC8[], D_003E7AD8[], D_003E7AE8[];
extern const char D_003E7AF8[], D_003E7B08[], D_003E7B18[], D_003E7B28[], D_003E7B38[], D_003E7B48[];
extern const char D_003E7B68[], D_003E7B78[], D_003E7B88[], D_003E7B98[], D_003E7BA8[], D_003E7BB8[];
extern const char D_003E7BC8[], D_003E7BD8[], D_003E7BE8[], D_003E7BF8[], D_003E7C08[], D_003E7C18[];
extern const char D_003E7C28[], D_003E7C38[];

extern u64 actor_get_flags(void *);
extern void FUN_002d9b10(void *, const char *, s32, const char *, const char *, const char *, const char *,
                         const char *, const char *, const char *, const char *, const char *, const char *,
                         const char *, const char *, const char *, const char *);
extern s32 FUN_002cb710(f32);
extern void FUN_002df1a8(Self *);
extern void FUN_00184458(s32, void **, s32);
extern f32 FUN_00166388(void);
extern void FUN_00163408(f32, f32, void *, s32, s32, s32, s32, s32, s32);
extern void FUN_00135ee8(void *, s32);

static inline void *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void atinge(void *o)
{
    f32 f = vfloat(vobj(o, 41), 9);

    f = f / FUN_00166388() + 10.0f;
    FUN_00163408(f, f, o, 0, 0, 0, 0, 0, 0);
}

void FUN_002dec40(Self *self)
{
    s32 bits = actor_get_flags(self) >> 23;
    s32 dead = bits & 1;

    if (self->warned == 0) {
        if (vfloat(vobj(self, 41), 11) < vfloat(vobj(self, 41), 9) * 0.5f) {
            self->line = D_003E7A58;
            self->mood = 4;
            self->warned = 1;
            FUN_002d9b10(self, D_003E7A68, 1, D_003E7690, D_003E7A78, D_003E7A88, D_003E7A98, D_003E7AA8,
                         D_003E7AB8, D_003E7AC8, D_003E7AD8, D_003E7AE8, D_003E7AF8, D_003E7B08, D_003E7B18,
                         D_003E7B28, D_003E7B38);
        }
    }
    if (self->state == 4 && FUN_002cb710(25.0f) && self->active == 0) {
        if (vfloat(vobj(self, 41), 11) > vfloat(vobj(self, 41), 9) * 0.25f) {
            self->mood = 1;
            self->line = D_003E7B48;
        }
    }
    if (!dead) {
        FUN_002df1a8(self);
    }
    {
        Ids ids = D_003E7B58;
        void *list[32];
        s32 i;
        s32 j;

        if (FUN_002cb710(1.0f) && self->active != 0) {
            if (self->said == 0) {
                FUN_002d9b10(self, D_003E7B68, 1, D_003E7B78, D_003E7B88, D_003E7B98, D_003E7BA8, D_003E7BB8,
                             D_003E7BC8, D_003E7BD8, D_003E7BE8, D_003E7BF8, D_003E7C08, D_003E7C18, D_003E7C28,
                             D_003E7C38, D_003E7850);
                self->said = 1;
            }
            for (i = 0; i < 3; i++) {
                FUN_00184458(ids.v[i], list, 32);
                for (j = 0; list[j] != 0; j++) {
                    f32 f = vfloat(vobj(list[j], 41), 9);

                    f = f / FUN_00166388() + 10.0f;
                    FUN_00163408(f, f, list[j], 0, 0, 0, 0, 0, 0);
                }
            }
        }
        if (FUN_002cb710(1.0f)) {
            for (j = 0; j < 3; j++) {
                FUN_00184458(ids.v[j], list, 32);
                for (i = 0; list[i] != 0; i++) {
                    void *o = list[i];

                    if (actor_get_flags(o) & 0x800000) {
                        if (!(actor_get_flags(o) & 0x200000)) {
                            FUN_00135ee8(o, 1);
                        }
                    } else if (self->i488 == 0xF) {
                        atinge(o);
                    }
                }
            }
        }
    }
}
