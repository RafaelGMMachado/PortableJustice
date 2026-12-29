/* FUN_0022f5d0 (SpellCreateCreature): no fim da animacao cria o aliado na frente do dono, com a vida do nivel, e um
   clarao em cima dele; depois encerra a magia. Nomes sao hipoteses. */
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

typedef struct SpellCreateCreature {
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
} SpellCreateCreature;

typedef SpellCreateCreature Self;

extern Handle D_003FB480;
extern char D_003F8E20[];
extern char D_003D8EB0[];
extern Actor *FUN_001846f0(char *, V3 *, s16, s32);
extern void FUN_00181ce8(void *);
extern s32 FUN_001ec920(void *, s32, Info *);
extern void *LightEffect_construct(void *, V3 *, void *, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

extern S32Ref D_003F7F60;
extern S32Ref D_003F736C;
extern s32 D_003A9DE8[];
extern void *FUN_0017b380(s32);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline f32 o_48(void *o) { VE *e = VENT(o, 0x48); return ((PFF)e->f)((char *)o + e->d); }

static inline void *o_148(void *o) { VE *e = VENT(o, 0x148); return ((PFP)e->f)((char *)o + e->d); }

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

/* valor do poder no nivel atual */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

void SpellCreateCreature_v4(Self *self, BYREF_PARAM(V3, at))
{ BYREF_LOCAL(V3, at)
    V3 pos;
    V3 tmp;
    V3 dir;

    comp_10(self->o->f830);
    if (self->f20 <= D_003F736C.v) {
        V3 *p = o_pos(self->o);
        f32 r = o_rad(self->o) * 4.0f;

        v3_set(&dir, FUN_00142c98(o_yaw(self->o)), FUN_00142d50(o_yaw(self->o)), 0.0f);
        v3_mul(&tmp, &dir, r);
        v3_add(&pos, p, &tmp);
        handle_set(&D_003FB480, FUN_001846f0(D_003F8E20, &pos, o_yaw(self->o) + 0x3FFF, 0));
        {
            s64 fl = actor_get_flags(handle_target(&D_003FB480)) & ~((s64)0xF000 << 21);

            fl |= (s64)0x8000 << 20;
            FUN_00188fd0(handle_target(&D_003FB480), fl);
        }
        {
            void *q = o_148(handle_target(&D_003FB480));
            VE *e = VENT(q, 0x40);
            char *t = (char *)q + e->d;

            ((PFVF)e->f)(t, stat(self, D_003D8EB0));
        }
        {
            void *q = o_148(handle_target(&D_003FB480));
            VE *e = VENT(q, 0x50);
            char *t = (char *)q + e->d;

            ((PFVF)e->f)(t, o_48(o_148(handle_target(&D_003FB480))));
        }
        FUN_00181ce8(handle_target(&D_003FB480));
        FUN_001ec920(handle_target(&D_003FB480), level(self), &self->def->info);
        tmp = *o_pos(handle_target(&D_003FB480));
        tmp.z += 120.0f;
        LightEffect_construct(FUN_0017b380(0xC8), &tmp, handle_target(&D_003FB480), 0, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f,
                     0.0f, 255.0f, 120.0f, 0.0f, 1.0f, -1.0f);
        end(self);
    }
}
