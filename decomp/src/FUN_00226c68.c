/* FUN_00226c68 (SpellFlurryoffists): um soco: busca quem esta a frente e, em cada um, solta 50 faiscas na mao e aplica o
   dano (o soco 6 empurra). Nomes sao hipoteses. */

#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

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

typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef void *(*PFP)(void *);

typedef f32 (*PFF)(void *);

typedef s32 (*PFI)(void *);

typedef struct SpellFlurryoffists {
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
    s32 count;              /* 0x30 */
    s32 frames;             /* 0x34 */
    s32 hit;                /* 0x38 */
    f32 time[7];            /* 0x3C: instante de cada soco */
    s32 event;              /* 0x58 */
    void *anim;             /* 0x5C */
} SpellFlurryoffists;

typedef SpellFlurryoffists Self;

extern void list_free_all(void *);

extern void FUN_00181bb8(s64 *);

extern void FUN_00181bd0(void);

extern f32 FUN_0019f790(Self *);

extern void FUN_001acd30(void *, void *, void *);

extern char D_006C5FB8[];

#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif

#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, List *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif

extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);

extern void particle_add(void *, V3 *, V3 *, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* sorteio do proprio objeto (LCG), 0 a 65535 */
static inline u32 rnd(Self *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline f32 rndf(Self *self) { return (f32)(s32)rnd(self) * 0.0000152587890625f; }

static inline f32 rnd1(Self *self) { return rndf(self) * 2.0f - 1.0f; }

/* ponto sorteado dentro da esfera de raio 1 */
static inline V3 rnd_ball(Self *self)
{
    V3 r;

    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 0.0f;
    do {
        r.x = rnd1(self);
        r.y = rnd1(self);
        r.z = rnd1(self);
    } while (v3_dot(&r, &r) > 1.0f);
    return r;
}

static inline void bone(Actor *o, s32 id, V3 *out, V3 *t)
{
    void *m = m_10(o_138(o));

    *t = *o_pos(o);
    FUN_0017e2c0(m, t, o_yaw(o), o->pool, id, out, 0, 1.0f);
}

void FUN_00226c68(Self *self)
{
    List list;
    V3 pos;
    V3 tmp;
    s64 mask;
    f32 r = o_rad(self->o) * 2.0f;
    Node *n;

    mask = (((s64)0xA102 << 17) | 0x8010) << 5;
    list.head = 0;
    FUN_00181bb8(&mask);
    pos = *o_pos(self->o);
#ifdef __mips__
    FUN_00322300(&pos, o_yaw(self->o), r, 120.0f, (s64)0xF000 << 21, &list, 0, 0.0f, 1);
#else
    FUN_00322300(&pos, o_yaw(self->o), (s64)0xF000 << 21, &list, 0, 1, r, 120.0f, 0.0f);
#endif
    FUN_00181bd0();
    n = list.head;
    while (n) {
        Actor *t = n->obj;

        if (t) {
            s32 i;
            f32 dmg;

            v3_zero(&pos);
            if (self->hit == 1 || self->hit == 2 || self->hit == 4 || self->hit == 6) {
                void *m = m_10(o_138(self->o));

                tmp = *o_pos(self->o);
                FUN_0017e2c0(m, &tmp, o_yaw(self->o), self->o->pool, 1, &pos, 0, 1.0f);
            } else {
                void *m = m_10(o_138(self->o));

                tmp = *o_pos(self->o);
                FUN_0017e2c0(m, &tmp, o_yaw(self->o), self->o->pool, 0, &pos, 0, 1.0f);
            }
            for (i = 0; i < 50; i++) {
                V3 v = rnd_ball(self);

                v3_mul(&tmp, &v, 50.0f);
                particle_add(D_006C5FB8, &pos, &tmp, 0.0f);
            }
            dmg = FUN_0019f790(self);
            if (self->hit == 6)
#ifdef __mips__
                FUN_00163408(t, self->o, dmg, dmg, 0x20000020, 0, 0, 0, 0);
#else
                FUN_00163408(dmg, dmg, t, self->o, 0x20000020, 0, 0, 0, 0);
#endif
            else
#ifdef __mips__
                FUN_00163408(t, self->o, dmg, dmg, 0x8000020, 0, 0, 0, 0);
#else
                FUN_00163408(dmg, dmg, t, self->o, 0x8000020, 0, 0, 0, 0);
#endif
            FUN_001acd30(t, self->o, self->def->name);
            n = n->next;
        }
    }
    list_free_all(&list);
}
