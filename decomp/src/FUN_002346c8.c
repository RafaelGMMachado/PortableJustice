/* FUN_002346c8 (SpellSledgeHammer): enquanto o botao esta apertado a marca se afasta (ate 360 ou uma parede); ao soltar,
   cria a onda. Encerra a magia no fim da animacao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct SpellSledgeHammer {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    f32 range;              /* 0x30 */
    s32 done;               /* 0x34 */
    s32 timer;              /* 0x38 */
    void *tex;              /* 0x3C */
    void *model;            /* 0x40 */
} SpellSledgeHammer;

typedef SpellSledgeHammer Self;

typedef struct Pad { s32 f0, f4, f8; u32 held; } Pad;

extern Pad *player_pad_input(s32);
extern s32 FUN_00188228(V3 *, V3 *, s32, V3 *, f32 *, f32);
extern s32 FUN_001ece30(Actor *, s32, Info *, f32);

extern S32Ref D_003F7F60;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

/* encerra a magia */
static inline void end(Self *self) { VE *e = &self->vt[2]; ((PFV)e->f)((char *)self + e->d); }

static inline void comp_10(Comp *c) { VE *e = &c->vt[2]; ((PFV)e->f)((char *)c + e->d); }

/* nivel da magia: o global de teste vale so de 1 a 5 */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.v >= 1 && D_003F7F60.v <= 5)
        return D_003F7F60.v;
    return l;
}

void SpellSledgeHammer_v4(Self *self, BYREF_PARAM(V3, at))
{ BYREF_LOCAL(V3, at)
    V3 pos;
    V3 tmp;
    V3 dir;
    V3 d2;
    f32 tall;

    comp_10(self->o->f830);
    if (!self->done) {
        s32 go = 0;

        if (player_pad_input(self->o->player)->held & 0x20) {
            f32 max;
            f32 r = self->range;
            V3 *p = o_pos(self->o);

            {
                Actor *o = self->o;

                v3_set(&dir, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
            }
            v3_mul(&tmp, &dir, r);
            v3_add(&pos, p, &tmp);
            {
                Actor *o = self->o;

                v3_set(&d2, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
            }
            v3_mul(&tmp, &d2, 3.0f);
            tall = 120.0f;
            if ((FUN_00188228(&pos, &tmp, 7, 0, &tall, 24.0f) ^ 1) & 1)
                self->range += 3.0f;
            max = 360.0f;
            if (max < self->range)
                go = 1;
        } else {
            go = 1;
        }
        if (go) {
            FUN_001ece30(self->o, level(self), &self->def->info, self->range);
            self->done = 1;
        }
    }
    if (--self->timer < 0 && self->done)
        end(self);
}
