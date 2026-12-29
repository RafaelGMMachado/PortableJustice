/* FUN_002a3070: solta o alvo agarrado: com `thrown` manda um evento de dano, senao cria um projetil.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat43 { f32 m[4][3]; } Mat43;
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Base { VEnt *vt; } Base;
typedef struct Handle { void *p; } Handle;

typedef struct Event {
    Handle src;
    Handle tgt;
    f32 amount;
    s32 fC;
    s32 f10;
    V3 v;
    s32 f20;
    s32 f24;
} Event;

typedef struct Self {
    char pad0[0x118];
    Handle target;      /* 0x118 */
    s32 released;       /* 0x11C no jogo (EE) */
} Self;

typedef struct Actor {
    char pad0[0x3F0];
    s32 held;           /* 0x3F0 */
} Actor;

struct Tab { char p0[0x6C]; Actor *obj; char p70[0x48]; };

extern struct Tab D_006C2D60[];

typedef void *(*GetFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef void (*PostFn)(void *, void *);

extern Base *handle_target(void *);
extern void handle_set(Handle *, void *);
extern void FUN_00380f70(Event *, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00259510(void *, Mat43 *);
extern void *FUN_0017b380(s32);
extern void *PhProp_construct_0029e5e0(void *, V3 *, f32, Mat43 *, void *, void *, void *, s32);
extern void FUN_0029d0b8(void *, s32);
extern void FUN_0029d108(void *, s32);
extern void FUN_00182110(void *);
extern s64 actor_get_flags(void *);

static inline Base *vget(Base *o, s32 n)
{
    VEnt *e = &o->vt[n];

    return (Base *)((GetFn)e->f)((char *)o + e->d);
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void handle_init(Handle *h, void *o)
{
    h->p = 0;
    handle_set(h, o);
}

static inline void event_init(Event *ev, void *src, void *tgt)
{
    handle_init(&ev->src, src);
    handle_init(&ev->tgt, tgt);
    ev->amount = 0.0f;
    ev->fC = 0;
    ev->f10 = 0;
    v3_zero(&ev->v);
    ev->f24 = 1;
    ev->f20 = 0;
}

static inline void release(s32 i)
{
    if (!(actor_get_flags(D_006C2D60[i].obj) & 0x800000))
        D_006C2D60[i].obj->held = 0;
}

static inline void mat_zero(Mat43 *m)
{
    lib_memset(m, 0, sizeof(Mat43));
}

void FUN_002a3070(Self *self, s32 thrown)
{
    Handle *h = &self->target;
    union { Event ev; V3 pos; } u;
    Mat43 m;

    if (h->p != 0) {
        if (thrown) {
            Base *o;
            VEnt *e;
            Base *x;

            event_init(&u.ev, handle_target(h), self);
            x = vget(handle_target(h), 41);
            e = &x->vt[11];
            u.ev.amount = ((FloatFn)e->f)((char *)x + e->d);
            o = handle_target(h);
            e = &o->vt[30];
            ((PostFn)e->f)((char *)o + e->d, &u.ev);
            FUN_00380f70(&u.ev, 2);
        } else {
            void *shot;
            void *a;
            void *b;
            Mat43 *mp;
            void *c;
            void *res;

            mat_zero(&m);
            FUN_00259510(handle_target(h), mp = &m);
            shot = FUN_0017b380(0x248);
            u.pos = *(V3 *)vget(handle_target(h), 1);
            a = vget(vget(handle_target(h), 39), 2);
            b = vget(vget(handle_target(h), 39), 4);
            c = vget(vget(handle_target(h), 39), 6);
            res = PhProp_construct_0029e5e0(shot, &u.pos, 1.0f, mp, a, b, c, 0x802A);
            if (res) {
                FUN_0029d0b8(res, 0);
                FUN_0029d108(res, 0x3C);
            }
            FUN_00182110(handle_target(h));
            self->released = 1;
        }
        release(0);
        release(1);
    }
}
