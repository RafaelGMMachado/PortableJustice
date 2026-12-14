/* Aplica o efeito no ator: soma no item já existente (com som na posição do alvo) ou cria um novo. */
#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct {
    VE *vtbl;
} Ent;

typedef struct {
    Ent ent;
    char pad004[0x58];
    /* 0x5C */ char target[4];
} Src;

typedef struct {
    char pad000[0x328];
    /* 0x328 */ s32 amount;
} Item;

typedef struct {
    char pad00[8];
    /* 0x08 */ f32 time;
} Params;

typedef struct {
    s32 f0;
    /* 0x04 */ Params *params;
    char pad08[0xC];
    /* 0x14 */ s32 f14;
    /* 0x18 */ s32 amount;
    char pad1C[0x128];
    /* 0x144 */ s32 f144;
    /* 0x148 */ void *effect;
} Obj;

asm(".extern D_003F9834, 4");
extern char *D_003F9834;
extern char D_003E4778[];
extern char D_006C9CB0[];
extern char D_006C9C58[];
extern char D_006C9D08[];

extern s64 FUN_00188fc8(Ent *);
extern void *FUN_00382f40(void);
extern void *FUN_00176f38(char *name, char *sub, s32 warn);
extern void FUN_001a4640(void *, Vec3 *, f32);
extern void FUN_0025a200(void **h, void *v);
extern void *FUN_0025a298(void *h);
extern void FUN_00174b78(void **h);
extern void *FUN_00137908(f32, Ent *, void *, s32, s32, char *, char *, char *, s32);

#define VENT(o, k) (&(o)->vtbl[k])

static inline Ent *getlist(Ent *o)
{
    VE *e = VENT(o, 42);
    return ((Ent *(*)(void *))e->f)((char *)o + e->d);
}

static inline Vec3 *getpos(Ent *o)
{
    VE *e = VENT(o, 1);
    return ((Vec3 *(*)(void *))e->f)((char *)o + e->d);
}

void FUN_00291f58(Obj *self, Src *src, Ent *actor, s32 unused, s32 *done)
{
    union {
        Vec3 pos;
        void *h;
    } u;

    if (FUN_00188fc8(actor) & ((s64)0xC000 << 21)) {
        Item *item;
        Ent *l;

        l = getlist(actor);
        {
            VE *e = VENT(l, 4);
            char *o = (char *)l + e->d;

            item = ((Item *(*)(void *, void *))e->f)(o, FUN_00382f40());
        }
        if (item) {
            void *snd = FUN_00176f38(D_003E4778, D_003F9834, 1);

            u.pos = *getpos(&src->ent);
            FUN_001a4640(snd, &u.pos, 1.0f);
            item->amount += self->amount;
        } else {
            void *v;

            u.h = 0;
            FUN_0025a200(&u.h, FUN_0025a298(src->target));
            v = FUN_0025a298(&u.h);
            self->effect = FUN_00137908(self->params->time, actor, v, self->amount, self->f14,
                                        D_006C9CB0, D_006C9C58, D_006C9D08, self->f144);
            FUN_00174b78(&u.h);
        }
    }
    *done = 1;
}
