/* FUN_0023f5d0: construtor de SpellThanaStrike (base FUN_0019f2c8); inicia a animacao e cria um raio por
   nivel, em pontos sorteados no plano em volta de `pos`. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95: { delta, indice, funcao }. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 0x006];
    s32 pool;               /* 0x0A8 */
    s8 slot;                /* 0x0AC */
    char p0AD[0x260 - 0x0AD];
    char **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x6F8 - 0x3E0];
    char action[4];         /* 0x6F8 */
} Owner;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    s32 f4, f8;
    Owner *obj;             /* 0x0C */
} Node;

typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Forced { s32 n; } Forced;

/* Parte comum das magias (construtor FUN_0019f2c8). */
#define SPELL_BASE \
    s32 x00; \
    u32 seed;               /* 0x04 */ \
    s32 level;              /* 0x08 */ \
    Def *st;                /* 0x0C */ \
    Owner *o;               /* 0x10 */ \
    f32 x14;                /* 0x14 */ \
    s32 mode;               /* 0x18 */ \
    s32 x1C;                /* 0x1C */ \
    s32 x20;                /* 0x20 */ \
    s32 x24;                /* 0x24 */ \
    s32 end;                /* 0x28 */ \
    void *vt                /* 0x2C */

/* raio que cai do alto; o mesmo tipo da FUN_00285c78 */
typedef struct Bolt {
    s32 fx;                 /* 0x00 */
    V3 a;                   /* 0x04 */
    V3 b;                   /* 0x10 */
    s32 time;               /* 0x1C */
    void *owner;            /* 0x20: handle */
} Bolt;

typedef struct ThanaStrike {
    SPELL_BASE;
    s32 tEnd;               /* 0x30 */
    void *anim;             /* 0x34 */
    s32 t1;                 /* 0x38 */
    s32 t2;                 /* 0x3C */
    f32 lerp;               /* 0x40: 0 a 1, do ponto sorteado ate a mao */
    Bolt *bolt[5];          /* 0x44 */
} ThanaStrike;

extern Forced D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nivel do poder: o global de teste vale so de 1 a 5. */
static inline s32 get_level(ThanaStrike *self)
{
    s32 n = self->level;

    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}


static inline V3 *o_pos(Owner *o)
{
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* sorteio do proprio objeto (LCG), 0 a 1 */
static inline f32 srand01(ThanaStrike *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

extern void Spell_construct(void *, s32, Owner *, s32, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 D_003F736C;
typedef struct Name { char *s; } Name;
asm(".extern D_003F8FE4, 4");
asm(".extern D_003F8FE8, 4");
asm(".extern D_003F8FEC, 4");
extern Name D_003F8FE4;
extern Name D_003F8FE8;
extern Name D_003F8FEC;
extern char D_003BB468[];

static inline f32 srange(ThanaStrike *self, f32 lo, f32 hi)
{
    return srand01(self) * (hi - lo) + lo;
}

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lib_memset(void *, s32, s32);
extern Bolt *FUN_0017c778(s32);
extern void handle_set(void **, void *);
extern void *handle_target(void **);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif

static inline void h_init(void **h)
{
    *h = 0;
    handle_set(h, 0);
}

static inline void v3_inc(V3 *v, V3 *o)
{
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void bolt_init(Bolt *p)
{
    v3_set(&p->a, 0.0f, 0.0f, 0.0f);
    v3_set(&p->b, 0.0f, 0.0f, 0.0f);
    h_init(&p->owner);
}

static inline void bolt_set(Bolt *p, V3 *a, V3 *b, s32 time, void *owner)
{
    p->a = *a;
    p->b = *b;
    asm("" : "+m"(p->b));
    p->time = time;
    handle_set(&p->owner, owner);
}

static inline s32 bolt_start(Bolt *p, V3 *pa, V3 *pb, V3 *a, V3 *b)
{
    void *o = p->owner;

    *a = *pa;
    *b = *pb;
    if (o != 0) {
        v3_inc(a, o_pos(handle_target(&p->owner)));
        v3_inc(b, o_pos(handle_target(&p->owner)));
    }
#ifdef __mips__
    return FUN_0018eb40(a, b, 10.0f, 0x82, 0xF, 0xC8007896, 0.5f);
#else
    return FUN_0018eb40(a, b, 0x82, 0xF, 0xC8007896, 10.0f, 0.5f);
#endif
}

ThanaStrike *SpellThanaStrike_construct(ThanaStrike *self, s32 a1, V3 *pos, s32 a3, Owner *o, s32 a5)
{
    V3 side;
    V3 dir;
    V3 p;
    V3 t30;
    V3 t40;
    V3 t50;
    V3 t60;
    V3 t70;
    s32 i;
    s32 n;

    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB468;
    self->tEnd = 0;
    self->anim = 0;
    self->t1 = 0;
    self->t2 = 0;
    self->lerp = 0.0f;
    self->tEnd = D_003F736C + FUN_001f4ba0(o, D_003F8FE8.s, D_003F8FE4.s, 0, 0x802, &self->anim, 0.1f);
    self->t1 = FUN_00108660(self->anim, 3, 0.28333333f);
    self->t2 = FUN_00108660(self->anim, 3, 0.14166667f);
    v3_set(&side, FUN_00142d50(o->yaw), -FUN_00142c98(o->yaw), 0.0f);
    v3_set(&dir, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
    lib_memset(self->bolt, 0, 0x14);
    n = get_level(self);
    for (i = 0; i < n; i++) {
        f32 u;
        f32 v;
        s32 time = 17;
        Bolt *b;

        p = *pos;
        p.z += 350.0f;
        u = srange(self, -200.0f, 200.0f);
        v = srange(self, -200.0f, 200.0f);
        t50 = side;
        v3_mul(&t40, &t50, u);
        t70 = dir;
        v3_mul(&t60, &t70, v);
        v3_add(&t30, &t40, &t60);
        v3_inc(&p, &t30);
        b = FUN_0017c778(0x24);
        bolt_init(b);
        bolt_set(b, &p, &p, time, 0);
        {
            s32 fx = bolt_start(b, &p, &p, &t30, &t40);

            self->bolt[i] = b;
            b->fx = fx;
        }
    }
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8FEC.s, 1), self->o, 1.0f);
    return self;
}
