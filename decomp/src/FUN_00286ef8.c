/* FUN_00286ef8: efeito de um golpe (hipotese: eletrico): agenda um item no
 * gerenciador, cria faixas sobre o corpo do alvo e aplica o dano. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Sub {
    char p0[0xC];
    VEnt *vt;            /* 0x0C */
} Sub;

typedef struct Target {
    VEnt *vt;
    char p4[0x728];
    Sub *subs[22];       /* 0x72C */
    s32 cur;             /* 0x784 */
    s32 p788;
    s32 mode;            /* 0x78C */
} Target;

typedef void (*ItemFn)(V3 *, f32);

typedef struct Item {
    ItemFn fn;           /* 0x00 */
    s32 timer;           /* 0x04 */
    f32 arg;             /* 0x08 */
    V3 pos;              /* 0x0C */
    void *owner;         /* 0x18 */
} Item;

typedef struct Trail {
    s32 id;              /* 0x00 */
    V3 a;                /* 0x04 */
    V3 b;                /* 0x10 */
    s32 timer;           /* 0x1C */
    s32 handle;          /* 0x20 */
} Trail;

typedef struct Mgr {
    char p0[0x58];
    s32 n_items;         /* 0x58 */
    s32 n_trails;        /* 0x5C */
    s32 n_fx;
    Item *items[100];    /* 0x64 */
    Trail *trails[60];   /* 0x1F4 */
} Mgr;

typedef struct Src {
    s32 p0;
    f32 *data;           /* 0x04 */
} Src;

extern struct { u32 seed; } D_003F7278;
extern V3 D_004D5838;

extern Mgr *FUN_00296300(void);
extern void FUN_00286958(V3 *, f32);
/* operator new do jogo; o gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void handle_set(s32 *, void *);
extern void *handle_target(s32 *);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, f32 *, s32, f32);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, f32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern u32 actor_get_flags(Target *);
extern s32 FUN_00163408(f32, f32, Target *, Obj *, u32, s32, f32 *, s32 *, V3 *);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline s32 is_none(s32 c)
{
    return c == 15;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_addeq(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void item_init(Item *it, ItemFn fn, s32 timer, f32 arg, V3 pos)
{
    it->timer = timer;
    it->arg = arg;
    it->fn = fn;
    it->pos = pos;
    it->owner = 0;
}

static inline void add_item(Mgr *m, ItemFn fn, V3 pos, void *owner, f32 arg)
{
    s32 i;

    for (i = 0; i < 100; i++) {
        if (!m->items[i]) {
            Item *it = __builtin_new(sizeof(Item));

            v3_set(&it->pos, 0.0f, 0.0f, 0.0f);
            item_init(it, fn, 25, arg, pos);
            m->items[i] = it;
            if (fn)
                it->owner = owner;
            m->n_items++;
            break;
        }
    }
}

static inline void add_trail(Mgr *m, V3 *a, V3 *b, void *owner, s32 timer)
{
    s32 i;

    for (i = 0; i < 60; i++) {
        if (!m->trails[i]) {
            Trail *t = __builtin_new(sizeof(Trail));
            V3 p;
            V3 q;

            v3_set(&t->a, 0.0f, 0.0f, 0.0f);
            v3_set(&t->b, 0.0f, 0.0f, 0.0f);
            t->handle = 0;
            handle_set(&t->handle, 0);
            t->a = *a;
            t->b = *b;
            t->timer = timer;
            handle_set(&t->handle, owner);
            {
            s32 h = t->handle;

            p = *a;
            q = *b;
            if (h) {
                v3_addeq(&p, (V3 *)vobj(handle_target(&t->handle), 1));
                v3_addeq(&q, (V3 *)vobj(handle_target(&t->handle), 1));
            }
            }
#ifdef __mips__
            t->id = FUN_0018eb40(&p, &q, 150, 8, 35.0f, 0xC87864FF, 0.5f);
#else
            t->id = FUN_0018eb40(&p, &q, 150, 8, 0xC87864FF, 35.0f, 0.5f);
#endif
            m->trails[i] = t;
            m->n_trails++;
            break;
        }
    }
}

void BrainiacLightningBallEffect_v6(Src *src, Obj *by, Target *target, f32 *out_amt, s32 *out_x)
{
    V3 off;
    f32 scale = 1.0f;

    v3_set(&off, 0.0f, 0.0f, vfloat(target, 7) * 0.75f);
    {
        add_item(FUN_00296300(), FUN_00286958, off, target, scale);
    }
    if (target && vobj(vobj(target, 39), 2)) {
        s32 count = FUN_00180d48(vobj(vobj(target, 39), 2));

        if (count > 0) {
            s32 k;

            for (k = 0; k < 10; k++) {
                s32 f0 = (s32)rnd() % count;
                s32 f1 = (s32)rnd() % count;
                V3 p;
                V3 q;

                v3_set(&p, 0.0f, 0.0f, 0.0f);
                v3_set(&q, 0.0f, 0.0f, 0.0f);
                {
                    void *a = vobj(vobj(target, 39), 2);
                    void *b = vobj(vobj(vobj(target, 36), 8), 11);

                    FUN_00180f88(a, b, &D_004D5838, vobj(target, 3), f0, &p, 0, 0, 1.0f);
                }
                {
                    void *a = vobj(vobj(target, 39), 2);
                    void *b = vobj(vobj(vobj(target, 36), 8), 11);

                    FUN_00180f88(a, b, &D_004D5838, vobj(target, 3), f1, &q, 0, 0, 1.0f);
                }
                {
                    s32 life = rnd() % 50 + 40;

                    add_trail(FUN_00296300(), &p, &q, target, life);
                }
            }
        }
    }
    if ((actor_get_flags(target) & 0x100000) && target) {
        s32 cur = target->cur;
        Obj *o;
        VEnt *e;

        if (!is_none(cur)) {
            Sub *s = target->subs[cur];

            e = &s->vt[5];
            if (((s32 (*)(void *, s32))e->fn)((char *)s + e->delta, 2))
                target->mode = 2;
        }
        o = vobj(target, 39);
        e = &o->vt[13];
        ((void (*)(void *, u32))e->fn)((char *)o + e->delta, 0x64AA7878);
    }
    FUN_00163408(src->data[2], src->data[2], target, by, 0x20, 0, out_amt, out_x, 0);
}
