#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define VC2(T, o, off, A, a, B, b) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A, B))e_->f)(o_ + e_->d, a, b); })

static inline V3 vpos(void *o)
{
    VE *e = VENT(o, 0x28);

    return ((V3 (*)(void *))e->f)((char *)o + e->d);
}

typedef struct Derived {
    s32 a;
    s32 b;
    void *vt;
    u16 x12;
    u16 x14;
    u8 x16;
} Derived;

typedef struct Self {
    char *vt;               /* 0x00 */
    void *obj;              /* 0x04 */
    Derived cur;            /* 0x08 */
    Derived prev;           /* 0x1C */
    s16 timer;              /* 0x30 */
    s32 flags;              /* 0x34 */
} Self;

extern char D_003B57F0[];
extern s32 FUN_00253da0(void *actor);
extern void FUN_0019d108(Derived *d, s32 v);
extern s32 FUN_0019d150(Derived *d);
extern s64 actor_get_flags(void *actor);
extern void ScriptFunction_construct_0019d000(Derived *d);
extern void FUN_0019d0c0(Derived *d, Derived *s);
extern void ScriptFunction_destroy(Derived *d, s32 flags);

static inline void derived_ctor(Derived *d)
{
    ScriptFunction_construct_0019d000(d);
    d->vt = D_003B57F0;
    d->x12 = 0;
    d->x14 = 0;
    d->x16 = 0;
}

static inline void derived_assign(Derived *d, Derived *s)
{
    FUN_0019d0c0(d, s);
    d->x12 = s->x12;
    d->x14 = s->x14;
    d->x16 = s->x16;
}

static inline void derived_dtor(Derived *d)
{
    d->vt = D_003B57F0;
    ScriptFunction_destroy(d, 2);
}

static inline void reset(Derived *d)
{
    Derived t;

    derived_ctor(&t);
    derived_assign(d, &t);
    derived_dtor(&t);
}

static inline void get_pos(V3 *out, void *o)
{
    VE *e = VENT(o, 0x28);

    ((void (*)(V3 *, void *))e->f)(out, (char *)o + e->d);
}

void StandardAction_v2(Self *self, void **pactor)
{
    void *actor = *pactor;
    u32 n;
    Derived *p;             /* prev e depois cur: a mesma variavel nos dois trechos */
    Derived *q;
#define st n

    p = &self->prev;
    if (p->b != 0x7FFFFFFF) {
        q = &self->cur;
        if (q->b != 0x7FFFFFFF) {
            s32 fl = self->flags;

            FUN_0019d108(q, FUN_00253da0(actor));
            FUN_0019d108(q, -1);
            FUN_0019d108(q, 0);
            FUN_0019d108(q, fl);
            FUN_0019d150(q);
        }
        derived_assign(q, p);
        reset(p);
        self->timer = -1;
    }
    {
    p = &self->cur;
    if (p->b != 0x7FFFFFFF) {
        n = p->x14;
        if (n == 0 || VC(s32, self->obj, 0x50) != 0 || self->timer == 0) {
            s32 anim = VC(s32, self->obj, 0x50);
            s32 fl = self->flags;
            s32 r;

            FUN_0019d108(p, FUN_00253da0(actor));
            FUN_0019d108(p, n);
            FUN_0019d108(p, anim);
            FUN_0019d108(p, fl);
            r = FUN_0019d150(p);
            if (r != 0)
                self->timer = r;
            if (r == -1 && p->x16 != 1 && p->x16 != 2 && p->x16 != 0x12)
                reset(&self->cur);
        }
        {
        q = &self->cur;
        if (q->b != 0x7FFFFFFF) {

            if (n <= 0xFFFE)
                q->x14 = n + 1;
            if (VC1(s32, self->obj, 0x38, s32, q->x12) == 0 && q->x16 != 1 && q->x16 != 2 && q->x16 != 0x12) {
                s32 fl = self->flags;

                FUN_0019d108(q, FUN_00253da0(actor));
                FUN_0019d108(q, -1);
                FUN_0019d108(q, 0);
                FUN_0019d108(q, fl);
                FUN_0019d150(q);
                reset(q);
            }
        }
        }
        if (self->timer >= 0)
            self->timer--;
    }
    }
    {
        st = self->cur.x16;

        if (st < 3) {
            if (actor_get_flags(actor) & 0x800000)
                VC2(void, self, 0x28, void *, actor, s32, 0x12);
            else if (self->flags & 0x200)
                VC2(void, self, 0x28, void *, actor, s32, 0x15);
            else if (self->flags & 4)
                VC2(void, self, 0x28, void *, actor, s32, 0x16);
        } else if (self->flags & 2) {
            if (st == 15 || st == 16) {
                V3 a, unused;

                a = vpos(VC(void *, actor, 0x118));
                if (a.x * a.x + a.y * a.y < 22500.0f) {
                    VC2(void, self, 0x28, void *, actor, s32, 1);
                    {
                        char *q = VC(char *, actor, 0x118);
                        VE *e = VENT(q, 0x30);
                        char *to = q + e->d;
                        V3 d;
                        V3 p;
                        V3 *pp = &p;

                        get_pos(pp, VC(void *, actor, 0x118));
                        d.x = 0;
                        d.z = p.z;
                        d.y = 0;
                        ((void (*)(void *, void *, V3 *))e->f)(to, actor, &d);
                    }
                }
            }
        }
        if (st == 12) {
            if (self->flags & 0x40)
                self->flags = (self->flags & 0xFFFFFDB9u) | 1;
        } else if (st == 13 || st == 14 || st == 20) {
            if (actor_get_flags(actor) & 0x800000)
                VC2(void, self, 0x28, void *, actor, s32, 0x12);
        } else if (st == 19) {
            if (actor_get_flags(actor) & 0x800000)
                VC2(void, self, 0x28, void *, actor, s32, 0x12);
        }
    }
}
