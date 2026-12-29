/* FUN_00227cf0 (SpellPinball): estado 1: pula de um alvo para o outro, com dano a cada chegada, e desenha o rastro entre os
   pulos. Nomes sao hipoteses. */

#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x10C];       /* 0x0A8 */
    struct Node *lock;      /* 0x1B4 */
    char p1B8[0xA8];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x18];
    s32 f3F8;               /* 0x3F8 */
    char p3FC[0x330];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 f4, f8;
    Actor *obj;             /* 0x0C */
} Node;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Forced { s32 n; } Forced;

typedef void *(*PFP)(void *);

typedef f32 (*PFF)(void *);

typedef struct SpellPinball {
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
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 timer;              /* 0x38 */
    s32 max;                /* 0x3C */
    s32 count;              /* 0x40 */
    s32 hits;               /* 0x44 */
    s32 cur;                /* 0x48 */
    s32 back;               /* 0x4C */
    Handle target[10];      /* 0x50 */
    V3 home;                /* 0x78 */
    V3 from;                /* 0x84 */
    void *anim;             /* 0x90 */
    void *sound;            /* 0x94 */
} SpellPinball;

typedef SpellPinball Self;

extern Forced D_003F7F60;

extern s32 D_003A9DE8[];

extern void *handle_target(Handle *);

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);

extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void *, f32);

extern s32 FUN_001a43f8(void *, void *, f32);

extern f32 FUN_0019f790(Self *);

extern void FUN_0019f538(Self *);

extern s32 FUN_001acb98(void *, void *);

extern void FUN_001acd30(void *, void *, void *);

extern f32 sqrtf(f32);  /* FUN_0036e610 */

extern void FUN_001346e8(void *, void *, V3 *, V3 *);

extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);

extern char D_006C6010[];

extern char D_003F89A8[];

extern char *D_003A9E58[5];

extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

extern void FUN_002274c8(Self *);

extern s32 FUN_002285e8(Self *);

extern void FUN_002282e8(Self *);

extern void FUN_002276a8(Self *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

/* Valor do poder no nivel atual. */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

/* sorteio do proprio objeto (LCG), 0 a 65535 */
static inline u32 rnd(Self *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline f32 rndf(Self *self) { return (f32)(s32)rnd(self) * 0.0000152587890625f; }

static inline Handle *at(Self *self, s32 i) { return ((Self *)(i * sizeof(Handle) + (__SIZE_TYPE__)self))->target; }

static inline void draw(void *fx, Actor *o, V3 *from) { FUN_001346e8(fx, o, from, o_pos(o)); }

void FUN_00227cf0(Self *self)
{
    if (!self->count) {
        self->state = 2;
        FUN_0019f538(self);
        return;
    }
    if (self->timer <= 0) {
        FUN_002274c8(self);
        if (self->hits >= self->max || !FUN_002285e8(self)) {
            self->state = 2;
            return;
        }
        if (!self->back) {
            if (self->count == 1) {
                FUN_002282e8(self);
                self->back = 1;
                self->timer = 9;
                return;
            }
        } else if (self->count == 1) {
            self->back = 0;
        }
        {
            V3 d;
            V3 v;
            V3 m;
            f32 len;
            f32 r;
            s32 hit;

            v3_sub(&d, o_pos(handle_target(at(self, self->cur))), o_pos(self->o));
            len = v3_len(&d);
            v3_scale(&d, 1.0f / len);
            r = o_rad(handle_target(at(self, self->cur)));
            r = len - (r + o_rad(self->o));
            FUN_002276a8(self, self->cur);
            self->from = *o_pos(self->o);
            self->o->f3F8 = 1;
            {
                Actor *o = self->o;

                v3_mul(&m, &d, r);
                v3_mul(&v, &m, 60.0f);
                hit = FUN_00186828(o, &v, 0, 1, 0, 0);
            }
            self->o->f3F8 = 0;
            FUN_001a43f8(self->sound, self->o, 1.0f);
            self->hits++;
            self->timer = 0x13;
            if (hit != 1) {
                f32 dmg = FUN_0019f790(self);
                s32 fl = FUN_001acb98(self->o, self->def->name) ? 0x8000120 : 0x8000020;

                if (rndf(self) < stat(self, D_003F89A8))
                    fl |= 0x800;
                { Actor *o = self->o; FUN_001f4ba0(o, D_003A9E58[0], D_003A9E58[rnd(self) % 5], 1, 0x802, 0, 0.02f); }
                FUN_00163408(dmg, dmg, handle_target(&self->target[self->cur]), self->o, fl, 0, 0, 0, 0);
                FUN_001acd30(handle_target(&self->target[self->cur]), self->o, self->def->name);
            }
        }
    } else {
        FUN_002276a8(self, self->cur);
        if (!self->back) {
            if (self->timer == 0x13)
                draw(D_006C6010, self->o, &self->from);
        } else {
            if (self->timer == 9)
                draw(D_006C6010, self->o, &self->from);
        }
        self->timer--;
    }
}
