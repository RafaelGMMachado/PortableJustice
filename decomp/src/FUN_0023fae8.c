/* FUN_0023fae8 (SpellThanaStrike): no primeiro quadro do golpe queima quem esta no cone e apaga os raios;
   antes dele, puxa o fim de cada raio ate a mao do dono e solta faiscas a partir dela. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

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

/* Valor do poder no nivel atual. */
static inline f32 stat(ThanaStrike *self, void *tbl)
{
    Info *info = &self->st->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)get_level(self)]);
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

extern s32 D_003F736C;
extern s32 FUN_00108860(void *, void *, s32, s32);
extern V3 FUN_001894d0(void *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif
extern void list_free_all(void *);
extern s32 lib_fixunssfsi(f32);

static inline s32 o_yaw(Owner *o)
{
    VE *e = &o->vt[3];

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void list_free(List *l)
{
    list_free_all(l);
}

/* gerente de efeitos agendados */
typedef struct Mgr {
    char p00[0x5C];
    s32 count;              /* 0x5C */
    char p60[0x1F4 - 0x60];
    Bolt *slot[60];         /* 0x1F4 */
} Mgr;

typedef struct Name { char *s; } Name;

asm(".extern D_003F8FF0, 4");
extern Name D_003F8FF0;
extern u32 D_003F7278;
extern char D_003F89A8[];
extern char D_006C6900[];
extern char D_006C68A8[];

extern f32 FUN_0019f790(ThanaStrike *);
#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, List *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern void FUN_00155c80(V3 *, f32, s32, void *, void *, s32);
extern void FUN_0011dd38(void *, f32, s32, void *, s32, s32, s32);
extern void FUN_00392cc8(void *, s32);
extern void FUN_0018ee58(s32, V3 *, V3 *, s32, s32);
extern Mgr *FUN_00296300(void);
extern Bolt *FUN_0017c778(s32);
extern void handle_set(void **, void *);
extern void *handle_target(void **);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif

static inline void v3_inc(V3 *v, V3 *o)
{
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void h_init(void **h)
{
    *h = 0;
    handle_set(h, 0);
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

static inline void v3_madd(V3 *v, V3 *d, f32 s)
{
    f32 x = d->x * s;
    f32 y = d->y * s;
    f32 z = d->z * s;

    v->x += x;
    v->y += y;
    v->z += z;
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
    return FUN_0018eb40(a, b, 8.0f, 0x3C, 8, 0xC8007896, 0.5f);
#else
    return FUN_0018eb40(a, b, 0x3C, 8, 0xC8007896, 8.0f, 0.5f);
#endif
}

/* reposiciona o raio ja criado */
static inline void bolt_move(Bolt *p, V3 *a, V3 *b, V3 *c, V3 *e)
{
    void **h = &p->owner;

    if (*h != 0) {
        v3_add(a, &p->a, o_pos(handle_target(h)));
        v3_add(b, &p->b, o_pos(handle_target(h)));
        FUN_0018ee58(p->fx, e, b, 0xFF, -1);
    } else {
        *a = p->a;
        *c = p->b;
        FUN_0018ee58(p->fx, e, c, 0xFF, -1);
    }
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * (1.0f / 65536.0f);
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 f_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } in;

    in.f = x;
    return (f32)in.u;
}

static inline f32 invsqrt(f32 bits)
{
    union {
        f32 f;
        s32 s;
    } out;

    out.s = lib_fixunssfsi(bits * -0.5f + 1.5973587e9f);
    return out.f;
}

#ifdef __mips__
void SpellThanaStrike_v4(ThanaStrike *self, V3 unused)
#else
void SpellThanaStrike_v4(ThanaStrike *self, BYREF_PARAM(V3, unused))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, unused)
#endif
    V3 hand;
    V3 *ph = &hand;
    s32 i;

    hand = FUN_001894d0(self->o, 0x13);
    if (self->t1 && !FUN_00108860(&self->o->pool, self->anim, self->t1, 1)) { {
        List list;
        union { V3 v; f32 f[4]; } pos;    /* 16 bytes: a vaga volta a servir a t30 */
        s64 mask;
        Node *n;
        f32 dmg;

        mask = ((s64)0xB002 << 22) | 0x300;
        list.head = 0;
        FUN_00181bb8(&mask);
        pos.v = *o_pos(self->o);
#ifdef __mips__
        FUN_00322300(&pos.v, o_yaw(self->o), 48.0f, 110.0f, (s64)0x9000 << 21, &list, 0, 0.0f, 1);
#else
        FUN_00322300(&pos.v, o_yaw(self->o), (s64)0x9000 << 21, &list, 0, 1, 48.0f, 110.0f, 0.0f);
#endif
        FUN_00181bd0();
        n = list.head;
        dmg = FUN_0019f790(self);
        FUN_00155c80(ph, 4.0f, 0, D_006C6900, D_006C68A8, 0);
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8FF0.s, 1), self->o, 1.0f);
        for (; n; n = n->next) {
            Owner *t = n->obj;
            u32 fl = 0x20000000;

            if (srand01(self) < stat(self, D_003F89A8))
                fl |= 0x800;
#ifdef __mips__
            FUN_00163408(t, self->o, dmg, dmg, fl, 0, 0, 0, 0);
#else
            FUN_00163408(dmg, dmg, t, self->o, fl, 0, 0, 0, 0);
#endif
            FUN_0011dd38(t, 0.0f, 0x1E, self->o, 0x96, 0x78, 0);
        }
        for (i = 0; i < 5; i++) {
            if (self->bolt[i])
                FUN_00392cc8(self->bolt[i], 3);
        }
        self->t1 = 0;
        list_free(&list);
    } }
    if (self->t2 && !FUN_00108860(&self->o->pool, self->anim, self->t2, 1))
        self->t2 = 0;
    if (self->t2 == 0 && self->t1 != 0) {
        V3 end;
        V3 t30;
        V3 t40;
        V3 t50;
        V3 t60;
        V3 t70;
        s32 time;
        s32 j;
        s32 k;
        Mgr *m;

        self->lerp += 2.0f / 17.0f;
        for (j = 0; j < 5; j++) {
            V3 *e = &end;

            if (self->bolt[j]) {
                Bolt *b = self->bolt[j];
                f32 k = self->lerp;

                t50 = b->a;
                v3_mul(&t40, &t50, 1.0f - k);
                t70 = hand;
                v3_mul(&t60, &t70, k);
                v3_add(&end, &t40, &t60);
                b->b = end;
                bolt_move(self->bolt[j], &end, &t30, &t40, e);
            }
        }
        end = hand;
        {
            V3 *q = &t50;
            f32 k;

            randdir(&t50);
            k = f_bits(t50.x * t50.x + t50.y * t50.y + t50.z * t50.z);
            time = 1;
            v3_scale(q, invsqrt(k));
            t40 = *q;
        }
        v3_madd(&hand, &t40, 5.0f);
        v3_sub(&t30, &end, &hand);
        v3_inc(&end, &t30);
        m = FUN_00296300();
        for (k = 0; k < 60; k++) {
            if (m->slot[k] == 0) {
                Bolt *b = FUN_0017c778(0x24);

                bolt_init(b);
                bolt_set(b, &hand, &end, time, 0);
                b->fx = bolt_start(b, &hand, &end, &t30, &t40);
                m->slot[k] = b;
                m->count++;
                break;
            }
        }
    }
    if (D_003F736C == self->tEnd) {
        VE *e = &((VE *)self->vt)[2];

        ((void (*)(void *))e->f)((char *)self + e->d);
    }
}
