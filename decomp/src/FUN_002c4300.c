/* FUN_002c4300: atualização por quadro de um personagem: soma o giro e o deslocamento pedidos pelos componentes
 * em `in`, vira para o alvo e freia quando está de costas para ele. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Ref { s32 p0[3]; s32 alive; };
struct Handle { struct Ref *ref; };
struct Ctl { char p0[0x4B0]; s32 state; char p4B4[0x20]; s32 count; };
struct Self { char *vt; char p4[0x2D8]; struct Ctl *ctl; };
struct In { void *obj; s32 f4; V3 move; u16 turn; };
struct Info { char p0[0x10]; u8 kind; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVF)(void *, void *, f32);
typedef void (*PFVI)(void *, void *, s32);
typedef void (*PFVVI)(void *, void *, void *, s32);
typedef void (*PFF1)(void *, f32);
typedef void (*PFR)(V3 *, void *);
typedef void (*PFRI)(V3 *, void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define VCALL(T, o, off, ...) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); \
    char *t_ = o_ + e_->d; ((T)e_->f)(t_, __VA_ARGS__); })
#define POS(o) ((V3 *)vget(o, 0x8))
#define YAW(o) vint(o, 0x18)

extern s32 FUN_002542d8(void *, void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern s32 FUN_00258c90(void *, V3 *);
extern void *handle_target(void *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3acc(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}
static inline s32 valid(struct Handle *h)
{
    s32 r = 0;

    if (h->ref)
        r = h->ref->alive != 0;
    return r;
}
static inline s32 isnt(struct Ctl *c, s32 n)
{
    return c->state != n;
}

static inline s32 k78(struct Ctl *c)
{
    s32 r;

    if (c->state == 7)
        goto yes;
    r = 0;
    if (c->state != 8)
        goto no;
yes:
    r = 1;
no:
    return r;
}
static inline s32 m78(struct Ctl *c)
{
    return isnt(c, 7) && isnt(c, 8);
}

void boss_BigBrainiacBehavior_v2(struct Self *self, struct In *in)
{
    V3 v;
    V3 t;
    V3 w;
    void *o = in->obj;
    void *m;
    s32 seen;
    s32 flag;
    struct Ctl *c;
    s32 b;

    VCALL(PFV, vget(self, 0x68), 0x10, in);
    VCALL(PFVF, vget(self, 0x40), 0x10, in, vflt(vget(o, 0x150), 0x68));
    in->turn += vint(vget(self, 0x40), 0x48);
    VCALL(PFV, vget(self, 0x38), 0x10, in);
    VCALL(PFVI, vget(self, 0x50), 0x10, in, 0);
    VCALL(PFVI, vget(self, 0x58), 0x10, in, 0);
    m = vget(vget(self, 0x50), 0x30);
    VCALL(PFVI, m, 0x10, in, 1);
    vint(vget(self, 0x48), 0x40);
    seen = FUN_002542d8(o, m);
    flag = k78(self->ctl);
    b = m78(self->ctl);
    asm("" : "=m"(self->ctl) : "m"(self->ctl)); /* força reler ctl */
    if (b) {
        VCALL(PFVVI, vget(self, 0x60), 0x20, in, m, flag);
    } else if (self->ctl->state == 8 && self->ctl->count >= 2) {
        VCALL(PFVVI, vget(self, 0x60), 0x20, in, m, flag);
    }
    v3set(&v, FUN_00142c98(YAW(o)), FUN_00142d50(YAW(o)), 0.0f);
    if (vint(vget(self, 0x38), 0x60) && vint(m, 0x20)) {
        if ((vint(vget(self, 0x48), 0x40) & 4) || !flag) {
            if (valid(vget(m, 0x30)))
                v = *POS(handle_target(vget(m, 0x30)));
            else
                v = *(V3 *)vget(m, 0x40);
        } else if (vint(vget(self, 0x60), 0x18)) {
            V3 *p = &t;
            void *c = vget(self, 0x60);
            struct VE *e = VENT(c, 0x28);

            ((PFR)e->f)(p, (char *)c + e->d);
            v = t;
        }
        if (seen && vint(o, 0x48) < 2) {
            f32 dy = v.y - POS(o)->y;

            in->turn += FUN_00142d70(dy, v.x - POS(o)->x) - YAW(o);
        } else {
            in->turn += (s32)((f32)FUN_00258c90(o, &v) * vflt(vget(o, 0x150), 0x68));
        }
    }
    if (((struct Info *)vget(vget(self, 0x38), 0x50))->kind == 2) {
        f32 k = 1.0f;
        f32 dy = v.y - POS(o)->y;
        s32 a = FUN_00142d70(dy, v.x - POS(o)->x) - YAW(o);
        f32 f;

        a = __builtin_abs(a);
        f = (s16)a;
        if (f > 16383.5f)
            k = 0.0f;
        else if (f > 9830.1006f)
            k -= f * 3.0518509e-05f;
        {
            V3 *p = &w;
            char *c = vget(self, 0x40);
            struct VE *e = VENT(c, 0x40);

            c += e->d;
            ((PFRI)e->f)(p, c, YAW(o));
        }
        v3scale(&t, &w, k);
        v3acc(&in->move, &t);
    } else {
        V3 *p = &t;
        char *c = vget(self, 0x40);
        struct VE *e = VENT(c, 0x40);

        c += e->d;
        ((PFRI)e->f)(p, c, YAW(o));
        v3acc(&in->move, &t);
    }
    if (vint(m, 0x20) && (vint(m, 0x88) & 0x8000))
        VCALL(PFV, vget(self, 0x68), 0x60, vget(m, 0x40));
    if (vint(m, 0x20) && vint(m, 0x68) == 1)
        VCALL(PFF1, vget(self, 0x68), 0x20, vflt(vget(self, 0x68), 0x28));
}
