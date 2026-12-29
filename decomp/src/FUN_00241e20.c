/* FUN_00241e20 (SpellBirdOfPrey): estado 2: puxa o dono pela corda até o alvo e aplica o golpe na chegada. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F9030, 4");

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 slot;               /* 0x368 */
    char p36C[0x2C4];
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Node { V3 pos; V3 vel; } Node;

/* corda (sistema de pontos) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    s32 f4;
    f32 len;                /* 0x08 */
    char p0C[8];
    Node *nodes;            /* 0x14 */
    V3 target;              /* 0x18 */
    s32 state;              /* 0x24 */
    char p28[0x58];
} Rope;

typedef struct SpellBirdOfPrey {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    Rope rope;              /* 0x34 */
    s32 end;                /* 0xB4 */
    void *anim;             /* 0xB8 */
    void *model;            /* 0xBC */
    void *tex;              /* 0xC0 */
    Actor *target;          /* 0xC4: handle */
    s32 trail;              /* 0xC8 */
} SpellBirdOfPrey;

typedef SpellBirdOfPrey Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

extern f32 sqrtf(f32);
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

typedef struct Forced { s32 n; } Forced;
extern Forced D_003F7F60;

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

extern char *D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);

/* Valor do poder no nível atual. */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

/* sorteio do próprio objeto (LCG), de 0 a 1 */
static inline s32 irand(Self *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}
static inline f32 frand(Self *r) { return irand(r) * (1.0f / 65536.0f); }

extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);

extern s32 D_003F736C;
extern char *D_003F9030;
extern char D_003F89A8[];
extern Actor *handle_target(Actor **);
extern s64 actor_get_flags(void *);
extern void FUN_00241d40(Self *);
extern V3 *FUN_00242890(V3 *, Self *);
extern void FUN_00197080(Rope *, f32);
extern s32 FUN_00186828(void *, V3 *, void *, s32, Actor **, s32);
extern f32 FUN_0019f790(Self *);
extern void FUN_001acd30(void *, void *, void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_001ade60(V3 *, Actor *, Actor *, s32, f32);

static inline s32 w_can(Weapon *w, s32 n) { VE *e = &w->vt[5]; return ((s32 (*)(void *, s32))e->f)((char *)w + e->d, n); }
static inline void set_mode(Actor *o, s32 n) { if (w_can(o->weapon[o->cur], n)) o->f78C = n; }

void FUN_00241e20(Self *self)
{
    V3 d;
    V3 v;
    Actor *hit;
    f32 len;
    f32 r;
    Actor **h = &self->target;

    if (!*h || (actor_get_flags(handle_target(h)) & 0x800000)) {
        set_mode(self->o, 10);
        self->o->f630 = 0;
        self->state = 3;
        return;
    }
    FUN_00241d40(self);
    if (D_003F736C < self->end)
        return;
    FUN_00242890(&v, self);
    v3_sub(&d, &v, o_pos(self->o));
    len = v3_len(&d);
    r = o_rad(self->o) + 6.0f;
    FUN_00197080(&self->rope, len * 0.5f);
    v3_scale(&d, 1080.0f / len);
    hit = 0;
    {
        Actor *o = self->o;

        if ((FUN_00186828(o, &d, o, 0, &hit, 0) & 3) || len < r) {
            f32 dmg = FUN_0019f790(self);

            if (hit && !(actor_get_flags(hit) & ((s64)0xC008 << 20))) {
                u32 flags = 0x8000000;

                v = *o_pos(self->o);
                FUN_001ade60(&v, self->o, hit, 0, 10.0f);
                FUN_001acd30(hit, self->o, self->def->name);
                if (frand(self) < stat(self, D_003F89A8))
                    flags |= 0x800;
                FUN_00163408(dmg, dmg, hit, self->o, flags, 0, 0, 0, 0);
            }
            self->end = D_003F736C + FUN_001f4ba0(self->o, 0, D_003F9030, 0, 0x802, &self->anim, 0.1f);
            self->state = 3;
        }
    }
}
