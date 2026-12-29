/* Primeiro estado do SpellTakeDown: espera o fim do agarrão, vira o alvo e o dono um para o outro e passa ao
 * estado dos golpes. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
#include "../include/common.h"

asm(".extern D_003F8B88, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 p4, p8;
    Actor *o;               /* 0x0C */
} Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Sheet;

typedef struct TakeDown {
    char p00[8];
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 event;              /* 0x38 */
    Handle target;          /* 0x3C */
    s32 held;               /* 0x40 */
    void *anim;             /* 0x44 */
} TakeDown;

extern s32 D_003F736C;
extern char *D_003F8B88;
extern char D_003DC0D0[];

extern Actor *handle_target(Handle *);
extern void FUN_001087f8(void *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern f32 FUN_0020d9b8(void);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 lib_fixunssfsi(f32);
extern short FUN_00142d70(f32 y, f32 x);
extern void FUN_00125130(Actor *, s32, s32, Actor *);

static inline Actor *vget(Actor *o, s32 n)
{
    VE *e = &o->vt[n];

    return ((Actor *(*)(void *))e->f)((char *)o + e->d);
}

static inline V3 *o_pos(Actor *o)
{
    return ((V3 *(*)(void *))o->vt[1].f)((char *)o + o->vt[1].d);
}

static inline s32 h_ok(Handle *h) { return h->p != 0; }

/* Avisa o componente de reações do alvo. */
static inline void react(Handle *h, s32 what)
{
    Actor *c = vget(vget(handle_target(h), 0x24), 7);
    VE *e = &c->vt[5];
    char *t = (char *)c + e->d;

    ((s32 (*)(void *, Actor *, s32))e->f)(t, handle_target(h), what);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline V3 v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    return *v;
}

static inline void set_yaw(Actor *o, f32 y, f32 x)
{
    VE *e = &o->vt[4];
    char *t = (char *)o + e->d;

    ((void (*)(void *, s32))e->f)(t, FUN_00142d70(y, x));
}

static inline void set_dir(Actor *o, V3 *d)
{
    VE *e = &o->vt[4];
    char *t = (char *)o + e->d;

    ((void (*)(void *, s32))e->f)(t, FUN_00142d70(d->y, d->x));
}

static inline void set_pos(Actor *o, Handle *h, V3 *p)
{
    VE *e = &o->vt[0x30];
    char *t = (char *)o + e->d;

    *p = *o_pos(handle_target(h));
    ((void (*)(void *, s32, BYREF(V3)))e->f)(t, 0, BYREF_ARG(*p));
}

void FUN_0020ddc0(TakeDown *self)
{
    V3 v;
    V3 t;

    if (D_003F736C >= self->tEnd) {
        if (self->target.p) {
            if (self->event) {
                void *snd;

                FUN_001087f8(self->anim, self->event);
                snd = lump_get_entry(self->owner->names[0], D_003DC0D0, 1);
                v = *o_pos(self->owner);
                FUN_001a4640(snd, &v, 1.0f);
            }
            self->tEnd = D_003F736C
                         + FUN_001f4ba0(self->owner, D_003F8B88, D_003F8B88, 1, 0x803, &self->anim, 0.02f) * 2;
            self->event = FUN_00108660(self->anim, 3, FUN_0020d9b8());
            self->state = 1;
        } else {
            ((void (*)(void *))self->vt[2].f)((char *)self + self->vt[2].d);
            return;
        }
    }
    if (h_ok(&self->target) && self->event) {
        if (!self->held) {
            if (!FUN_00108860(self->owner->pool, self->anim, self->event, 1)) {
                V3 *a = o_pos(self->owner);

                v3_sub(&v, a, o_pos(handle_target(&self->target)));
                t = v3_normalize(&v);
                set_dir(handle_target(&self->target), &v);
                react(&self->target, 0x11);
                set_yaw(self->owner, -v.y, -v.x);
                self->event = FUN_00108660(self->anim, 3, 0.4f);
                self->held = 1;
            }
            set_pos(self->owner, &self->target, &v);
        } else if (!FUN_00108860(self->owner->pool, self->anim, self->event, 1)) {
            self->event = 0;
            {
                Actor *o = self->owner;

                FUN_00125130(o, 7, 1, handle_target(&self->target));
            }
        }
    }
}
