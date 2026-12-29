#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define VC2(T, o, off, A, a, B, b) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A, B))e_->f)(o_ + e_->d, a, b); })

extern s32 lib_fixunssfsi(f32);
typedef struct Base { s32 a, id; char *vt; } Base;
/* evento de animacao: referencia mais o estado pedido */
typedef struct Ev {
    Base b;
    u16 fC;
    u16 fE;
    u8 state;
} Ev;
typedef struct Hit {
    void *h0;
    void *h1;
    f32 f8;
    s32 fC;
    s32 f10, f14, f18, f1C, f20;
    s32 f24;
} Hit;
typedef struct Fsm {
    char *vt;
    s32 f4;
    Ev cur;
    Ev next;
    s32 p30;
    u32 flags;
} Fsm;
typedef struct Comp { char p0[8]; char *vt; } Comp;

extern char D_003B57F0[];
extern s32 D_003FAA60;
extern char D_003E6180[], D_003E6190[], D_003E61A0[], D_003E61B0[], D_003E61C0[], D_003E61D0[], D_003E61E0[], D_003E61F0[], D_003E6200[], D_003E6210[], D_003E6220[], D_003E6238[], D_003E6250[], D_003E6260[], D_003E6278[], D_003E6290[], D_003E62A0[], D_003E62B8[], D_003E62C8[], D_003E62D8[], D_003E62F0[];
extern void FUN_00136610(void *);
extern void *EffectFlyingInertia_type(void);
extern void *FUN_00380ef8(void *);
extern void ScriptFunction_construct_0019d000(void *);
extern void ScriptFunction_construct_0019d028(void *, void *);
extern void ScriptFunction_destroy(void *, s32);
extern void FUN_0019d0c0(void *, void *);
extern void *handle_target(void *);
extern void handle_set(void **, void *);
extern void FUN_00380f70(void *, s32);

static inline s32 ne(s32 a, s32 b) { return a != b; }
static inline s32 n2(s32 a, s32 b) { b ^= a; return b; }
static inline void ref_init(void **h, void *o) { *h = 0; handle_set(h, o); }
static inline void hit_init(Hit *s, void *o)
{
    ref_init(&s->h0, o);
    ref_init(&s->h1, 0);
    s->f8 = 0;
    s->f10 = 0;
    s->f14 = 0;
    s->f18 = 0;
    s->f1C = 0;
    s->f20 = 0;
    s->f24 = 1;
}
static inline void ev_from(Ev *e, Base *r, s32 st) { ScriptFunction_construct_0019d028(e, r); e->b.vt = D_003B57F0; e->fC = 0; e->fE = 0; e->state = st; }
static inline void ev_init(Ev *e) { ScriptFunction_construct_0019d000(e); e->b.vt = D_003B57F0; e->fC = 0; e->fE = 0; e->state = 0; }
static inline void ev_done(Ev *e) { e->b.vt = D_003B57F0; ScriptFunction_destroy(e, 2); }
static inline void ev_copy(Ev *d, Ev *s) { FUN_0019d0c0(d, s); d->fC = s->fC; d->fE = s->fE; d->state = s->state; }
static inline void *owner_of(void *t) { return handle_target(VC(void *, VC(void *, t, 0x128), 0x18)); }

#define ONE (n2(st, 1))
#define LAST(k) (ne(st, (k)))
s32 StandardAction_v5(Fsm *self, void *t, s32 st)
{
    s32 ok;
    char *name;
    s32 cur;

    if (st == 19)
        return 0;
    if (st == 0)
        return 0;
    ok = 1;
    cur = VC(Ev *, self, 0x50)->state;
    switch (cur) {
    case 0:
        break;
    case 9:
        {
            s32 bad = ne(st, 18) && ne(st, 1);

            if (bad)
                ok = 0;
        }
        break;
    case 10:
        {
            s32 bad = ne(st, 18) && ONE && LAST(15);

            if (bad)
                ok = 0;
        }
        break;
    case 13:
        if (st == 13) {
            if (self->cur.fE <= 14)
                ok = 0;
        } else {
            s32 bad = ne(st, 18) && ne(st, 14) && ne(st, 15) && ne(st, 16) && ne(st, 17);

            if (bad)
                ok = 0;
        }
        if (self->flags & 8)
            ok = 1;
        break;
    case 14:
        {
            s32 bad = ne(st, 18) && ne(st, 15) && ne(st, 16) && ne(st, 17);

            if (bad)
                ok = 0;
        }
        break;
    case 15:
    case 16:
        {
            s32 bad = ne(st, 18) && ne(st, 11) && ne(st, 12) && ne(st, 1);

            if (bad)
                ok = 0;
        }
        break;
    case 17:
        {
            s32 bad = ne(st, 18) && ne(st, 17) && ONE && LAST(12);

            if (bad)
                ok = 0;
        }
        break;
    case 18:
        ok = 0;
        break;
    case 1:
        if (st == 1)
            ok = 0;
        break;
    case 20:
        if (st == 20 && self->cur.fE <= 14)
            ok = 0;
        break;
    default:
        if (cur == st)
            ok = 0;
        break;
    }
    if (ok && (self->flags & 8) && st == 20)
        ok = 0;
    if (!ok)
        return 0;
    name = 0;
    switch (st) {
    case 0:
        break;
    case 1:
        name = D_003E6180;
        break;
    case 2:
        name = D_003E6190;
        break;
    case 3:
        name = D_003E61A0;
        break;
    case 4:
        name = D_003E61B0;
        break;
    case 5:
        name = D_003E61C0;
        break;
    case 6:
        name = D_003E61D0;
        break;
    case 7:
        name = D_003E61E0;
        FUN_00136610(t);
        break;
    case 8:
        name = D_003E61F0;
        {
            void *m = VC(void *, t, 0x150);
            VE *e = VENT(m, 0x20);
            char *o = (char *)m + e->d;
            Comp *c = ((Comp *(*)(void *, void *))e->f)(o, EffectFlyingInertia_type());

            if (c) {
                VE *w = (VE *)(c->vt + 0xA8);
                ((void (*)(void *, s32))w->f)((char *)c + w->d, 3);
            }
        }
        break;
    case 9:
        name = D_003E6200;
        break;
    case 10:
        name = D_003E6210;
        break;
    case 11:
        name = D_003E6220;
        break;
    case 12:
        name = D_003E6238;
        break;
    case 13:
        name = D_003E6250;
        break;
    case 14:
        name = D_003E6260;
        break;
    case 15:
        name = D_003E6278;
        break;
    case 16:
        name = D_003E6290;
        break;
    case 17:
        name = D_003E62A0;
        break;
    case 18:
        name = D_003E62B8;
        break;
    case 20:
        name = D_003E62C8;
        break;
    case 21:
        name = D_003E62D8;
        break;
    case 22:
        name = D_003E62F0;
        break;
    }
    {
        Ev ev;
        Base ref;
        Hit hit;

        if (name) {
            void *lib;
            VE *e;
            Base *rp = &ref;

            lib = FUN_00380ef8(VC(void *, VC(void *, t, 0x140), 0x10));
            e = VENT(lib, 8);
            ref = ((Base (*)(void *, char *))e->f)((char *)lib + e->d, name);
            ev_from(&ev, rp, st);
            ScriptFunction_destroy(rp, 2);
            if (ev.b.id != 0x7FFFFFFF) {
                VC1(void, self, 0x48, Ev *, &ev);
                ok = 1;
            } else {
                ok = 0;
            }
            ev_done(&ev);
        } else {
            ok = 0;
        }
        if (ok) {
            if ((self->flags & 0x100) && !(st == 1 || st == 2) && st != 19) {
                VC1(void, VC(void *, t, 0x128), 0x28, void *, t);
                hit_init(&hit, owner_of(t));
                hit.f8 = VC(f32, VC(void *, owner_of(t), 0x148), 0x48);
                VC1(void, owner_of(t), 0xF0, Hit *, &hit);
                self->flags &= ~0x100;
                FUN_00380f70(&hit, 2);
            }
            switch (st) {
            case 7:
                break;
            case 17:
                VC2(void, self, 0x30, void *, t, s32, 0x200);
                break;
            case 11:
                VC2(void, self, 0x30, void *, t, s32, 4);
                break;
            case 12:
                if (!(self->flags & 0x40))
                    VC2(void, self, 0x30, void *, t, s32, 0x200);
                break;
            case 18:
                if (!(D_003FAA60 & 0x400) && (self->flags & 2))
                    VC2(void, self, 0x30, void *, t, s32, 1);
                break;
            case 21:
            case 22:
                VC2(void, self, 0x30, void *, t, s32, 1);
                break;
            }
        } else {
            switch (st) {
            case 11:
            case 12:
                ev_init(&ev);
                ev_copy(&self->cur, &ev);
                ev_done(&ev);
                ev_init(&ev);
                ev_copy(&self->next, &ev);
                ev_done(&ev);
                break;
            case 21:
            case 22:
                VC2(void, self, 0x30, void *, t, s32, 1);
                break;
            }
        }
    }
    return ok;
}
