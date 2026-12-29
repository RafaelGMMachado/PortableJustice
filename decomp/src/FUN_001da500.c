/* FUN_001da500: estado do personagem que vai ate um objeto e interage com ele (0 = chega, 1 = pega, 2/3 = termina).
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 a, b; } Key;
struct VE { s16 d; s16 i; void *f; };
struct VT { s32 off; void *ti; };
struct Sub { char p0[0xC]; char *vt; };
struct Ent;
struct H { char p0[0xC]; struct Ent *w; };
struct Res { void *f0; char p4[0x100]; void *f104; char p108[4]; void *f10C; char p110[4]; void *f114; };
struct Slot { char p0[0x1C]; u16 flags; char p1E[2]; };
struct Pool { char p0[4]; s8 n; char p5; u16 flags; struct Slot slot[8]; };

/* objeto do cenario ou personagem */
struct Ent {
    char *vt;               /* 0x000 */
    char p4[0x28];
    char *name;             /* 0x02C */
    char p30[0x78];
    struct Pool pool;       /* 0x0A8 */
    char p1B0[0xB0];
    struct Res *res;        /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x3C0];
    struct Sub *sub[22];    /* 0x72C */
    s32 f784;               /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
    char p790[0x9C];
    s32 f82C;               /* 0x82C */
};
struct Door { char p0[0xF0]; s32 fF0; s32 fF4; };

struct Self {
    struct Ent *obj;        /* 0x00 */
    char p4[0xC];
    s8 state;               /* 0x10 */
    char p11[3];
    struct H *h14;          /* 0x14 */
    V3 v18;                 /* 0x18 */
    s32 f24;                /* 0x24 */
    s32 f28;                /* 0x28 */
    V3 v2C;                 /* 0x2C */
};
struct Tab { s32 w; char p4[0xB4]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVI)(void *, s32);
typedef s32 (*PFII)(void *, s32);
typedef void (*PFVV)(void *, void *, void *);
typedef s32 (*PFM)(void *, Key *, Key *, Key *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define SETPOS(o, p) VCALL1(PFV, o, 0x10, p)
#define YAW(o) vint(o, 0x18)
#define SETYAW(o, v) VCALL1(PFVI, o, 0x20, v)

extern f32 sqrtf(f32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_001354e8(void *, s32);
extern s32 FUN_0013e030(void *);
extern s16 FUN_00142d70(f32, f32);
extern void gads_manager_create(void);
extern void FUN_0015ead0(s32, f32);
extern s32 FUN_00167d10(void);
extern void FUN_00174bc8(void *, void *, void *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);
extern s64 actor_get_flags(void *);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern Key *string_key_make(Key *, char *);
extern s32 FUN_001c5478(void *, s32, void *, void *);
extern s32 FUN_001c8be8(void *, f32);
extern void FUN_001ca4e8(void *, s32);
extern void FUN_001ca520(void *);
extern void FUN_001cc6b8(void *);
extern struct Ent *FUN_001dbc58(struct Self *, V3 *, s32, V3 *, V3 *);
extern void FUN_0026d390(void *, s32);
extern void FUN_0026d478(void *, s32);
extern s32 lib_fixunssfsi(f32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void *lib_memset(void *, s32, s32);
extern void lib_sprintf(void *, void *, s32);
extern s32 lib_strcasecmp(char *, char *);
extern void GameObject_type(void);
extern void Breakable_type(void);
extern void ScriptActor_type(void);

extern u32 D_003F7278;
extern char **D_003F7540;
extern struct Tab D_006C2D60[];
extern char D_003D8598[], D_003D85A8[], D_003D85B8[], D_003D85C8[], D_003D85D8[], D_003D85E8[];
extern char D_003D85F8[], D_003D8608[], D_003D8618[], D_003D8630[], D_003D8640[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3addto(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}
static inline void v3subto(V3 *v, V3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}
static inline void v3mul(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline V3 *v3norm(V3 *v)
{
    v3mul(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    return v;
}
/* o original copia o valor e aplica abs.s no proprio registrador */
static inline f32 fabs_reg(f32 x)
{
#ifdef __mips__
    __asm__("abs.s %0,%0" : "=f"(x) : "0"(x));
    return x;
#else
    return __builtin_fabsf(x);
#endif
}
static inline f32 v3dist(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}
static inline s32 setstate(struct Ent *o, s32 n)
{
    struct Sub *t = o->sub[o->f784];
    struct VE *e = (struct VE *)(t->vt + 0x28);

    if (!((PFII)e->f)((char *)t + e->d, n))
        return 0;
    o->f78C = n;
    return 1;
}
/* dynamic_cast do g++; macro para o destino entrar direto na chamada */
#define CAST(r, p, to) \
    if (!(p)) { \
        r = 0; \
    } else { \
        struct VT *vt_ = *(struct VT **)(p); \
        r = FUN_00346850(vt_->ti, to, 1, (char *)(p) + (s16)vt_->off, FUN_003887f0, p); \
    }
static inline char **mgr(void)
{
    if (!D_003F7540)
        gads_manager_create();
    return D_003F7540;
}
#define QUERY(off, a, b, c, x, y, z) ({ \
    char **m_ = mgr(); \
    struct VE *e_ = VENT(m_, off); \
    char *self_ = (char *)m_ + e_->d; \
    FUN_001a74d8(a, x); \
    FUN_001a74d8(b, y); \
    FUN_001a74d8(c, z); \
    ((PFM)e_->f)(self_, a, b, c); })

/* a 1a consulta casa como macro e a 2a como inline (CODEGEN_MAP C38) */
static inline s32 query(s32 off, Key *a, Key *b, Key *c, char *x, char *y, char *z)
{
    char **m = mgr();
    struct VE *e = VENT(m, off);
    char *self = (char *)m + e->d;

    string_key_make(a, x);
    string_key_make(b, y);
    string_key_make(c, z);
    return ((PFM)e->f)(self, a, b, c);
}

/* liga bits no componente 0x138 do objeto */
#define ORFLAGS(o1, o2, k) { \
    char *c_ = vget(o1, 0x138); \
    struct VE *e_ = VENT(c_, 0x48); \
    char *self_ = c_ + e_->d; \
    ((PFVI)e_->f)(self_, vint(vget(o2, 0x138), 0x40) | (k)); \
}

static inline u32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline s32 is578(s32 w)
{
    s32 r = 0;

    if (w == 5 || w == 7 || w == 8)
        r = 1;
    return r;
}
static inline s32 isopen(struct Door *d)
{
    s32 r = 0;

    if (d->fF0)
        r = d->fF4 == 0;
    return r;
}
/* os ramos dividem a mesma regiao da pilha (CODEGEN_MAP C34) */
union Locals {
    struct { V3 v; f32 pad; } s[8];
    struct { Key k; s32 pad[2]; } k[8];
    char buf[0x20];
};
#define S(off) (l.s[(off) >> 4].v)
#define K(off) (&l.k[(off) >> 4].k)

void PlayerStateLiftObject_v3(struct Self *self, void *in)
{
    union Locals l;

    switch (self->state) {
    case 0: {
        struct Ent *t;
        s16 ang;
        f32 az;

        v3set(&S(0x00), 0.0f, 0.0f, 0.0f);
        v3set(&S(0x10), 0.0f, 0.0f, 0.0f);
        S(0x20) = *POS(self->obj);
        t = FUN_001dbc58(self, &S(0x20), YAW(self->obj), &S(0x00), &S(0x10));
        if (t && !vint(vget(t, 0x130), 0x50)) {
            v3set(&S(0x20), 0.0f, 0.0f, 0.0f);
            {
                f32 x = S(0x10).x * vflt(self->obj, 0x28);
                f32 y = S(0x10).y * vflt(self->obj, 0x28);

                v3set(&S(0x40), x, y, 0.0f);
            }
            v3add(&S(0x30), &S(0x00), &S(0x40));
            S(0x20) = S(0x30);
            ang = FUN_00142d70(-S(0x10).y, -S(0x10).x);
            self->v2C = S(0x10);
            S(0x30) = *POS(self->obj);
            v3sub(&S(0x60), &S(0x20), &S(0x30));
            v3scale(&S(0x50), &S(0x60), 60.0f);
            FUN_00186828(self->obj, &S(0x50), 0, 0, 0, 0);
            S(0x50) = *POS(self->obj);
            v3sub(&S(0x70), &S(0x50), &S(0x20));
            az = fabs_reg(S(0x70).z);
            if (S(0x70).x * S(0x70).x + S(0x70).y * S(0x70).y > 1.0f || az > 6.0f) {
                SETPOS(self->obj, &S(0x30));
            } else {
                SETYAW(self->obj, ang);
                FUN_00174bc8(&self->h14, (char *)t + 0x20, t);
                self->v18 = *POS(t);
                FUN_00106a88(0.0f, &self->obj->pool, self->obj->res->f104, 0x806);
                {
                    struct Ent *o = self->obj;
                    s32 w = D_006C2D60[o->f368].w;

                    if (w == 9) {
                        ORFLAGS(o, self->obj, 2)
                    } else if (w == 11 || w == 12) {
                        ORFLAGS(o, self->obj, 1)
                    } else if (w == 3 && FUN_00167d10() == 11) {
                        ORFLAGS(self->obj, self->obj, 1)
                    }
                }
                self->state = 1;
                return;
            }
        }
        setstate(self->obj, self->obj->f788);
        break;
    }
    case 1: {
        s32 r = FUN_001c8be8(self->obj, 2.0f);

        FUN_001c5478(self->obj, 5, in, 0);
        if (r & 0x10) {
            struct Ent *t;

            if (self->h14 && (t = self->h14->w, v3dist(&self->v18, POS(t)) < 5.0f)
                && (vint(vget(t, 0x130), 0x20) & 1)
                && !(actor_get_flags(t) & 0x100)
                && !(actor_get_flags(t) & 0x800000)
                && !vint(vget(t, 0x130), 0x50)
                && !vint(vget(t, 0x128), 0x38)) {
                struct Ent *a;
                struct Ent *b;
                s32 hit;
                s32 w;

                CAST(a, t, ScriptActor_type)
                if (a && !(actor_get_flags(a) & ((s64)0x8000 << 19))) {
                    if (vflt(a, 0x38) > 48.0f) {
                        s16 ang;
                        V3 *q;

                        S(0x00) = *POS(a);
                        S(0x10).z = -24.0f;
                        S(0x10).x = 0.0f;
                        S(0x10).y = 0.0f;
                        v3addto(&S(0x00), &S(0x10));
                        q = POS(self->obj);
                        v3sub(&S(0x20), q, POS(a));
                        S(0x30) = *v3norm(&S(0x20));
                        S(0x30).z = 0.0f;
                        S(0x30).x = S(0x20).y;
                        S(0x30).y = -S(0x20).x;
                        if (!lib_strcasecmp(a->name, D_003D8598)) {
                            v3scale(&S(0x40), &S(0x20), -15.0f);
                            v3addto(&S(0x00), &S(0x40));
                        }
                        if (!lib_strcasecmp(a->name, D_003D85A8)) {
                            v3scale(&S(0x40), &S(0x30), 2.0f);
                            v3subto(&S(0x00), &S(0x40));
                        }
                        v3scale(&S(0x40), &S(0x20), 8.0f);
                        v3addto(&S(0x00), &S(0x40));
                        ang = FUN_00142d70(-S(0x20).y, -S(0x20).x);
                        SETPOS(a, &S(0x00));
                        SETYAW(a, ang);
                    } else {
                        s16 ang;
                        V3 *q;

                        S(0x00) = *POS(a);
                        v3set(&S(0x10), 0.0f, 0.0f, 10.0f);
                        v3addto(&S(0x00), &S(0x10));
                        q = POS(self->obj);
                        v3sub(&S(0x20), q, POS(a));
                        S(0x30) = *v3norm(&S(0x20));
                        if (!lib_strcasecmp(a->name, D_003D85B8)) {
                            v3scale(&S(0x30), &S(0x20), -15.0f);
                            v3addto(&S(0x00), &S(0x30));
                        }
                        if (!lib_strcasecmp(a->name, D_003D85C8))
                            S(0x00).z -= 10.0f;
                        ang = FUN_00142d70(-S(0x20).y, -S(0x20).x);
                        SETPOS(a, &S(0x00));
                        SETYAW(a, ang);
                    }
                }
                hit = 0;
                if (QUERY(0x80, K(0x00), K(0x10), K(0x20), D_003D85D8, t->name, D_003D85E8)) {
                    char *name = t->name;

                    hit = query(0x58, K(0x30), K(0x40), K(0x50), D_003D85D8, name, D_003D85E8) == 1;
                }
                self->f24 = hit;
                self->f28 = vint(t, 0x48);
                CAST(b, t, Breakable_type)
                if (b) {
                    char *name;

                    if (self->f24) {
                        FUN_0026d390(b, 0);
                        FUN_0015ead0(0, ((f32)self->f28 + 1.0f) * 3.0f);
                    }
                    name = b->name;
                    if (!lib_strcasecmp(name, D_003D85F8)) {
                        s16 ang;
                        V3 *q, *p;

                        S(0x00) = *POS(b);
                        q = POS(self->obj);
                        p = POS(b);
                        v3set(&S(0x10), q->x - p->x, q->y - p->y, 0.0f);
                        S(0x20) = *v3norm(&S(0x10));
                        S(0x20).z = 0.0f;
                        S(0x20).x = S(0x10).y;
                        S(0x20).y = -S(0x10).x;
                        v3set(&S(0x30), S(0x20).x * 8.0f, S(0x20).y * 8.0f, S(0x20).z);
                        v3addto(&S(0x00), &S(0x30));
                        ang = FUN_00142d70(-S(0x10).y, -S(0x10).x);
                        SETPOS(b, &S(0x00));
                        SETYAW(b, ang);
                    } else if (!lib_strcasecmp(name, D_003D8608)) {
                        s16 ang;

                        S(0x00) = *POS(b);
                        v3sub(&S(0x10), POS(self->obj), &S(0x00));
                        ang = FUN_00142d70(-S(0x10).y, -S(0x10).x);
                        S(0x00).z += 12.0f;
                        SETPOS(b, &S(0x00));
                        SETYAW(b, ang);
                    } else if (!lib_strcasecmp(name, D_003D8618)) {
                        struct VE *e = VENT(b, 0x20);
                        char *o = (char *)b + e->d;

                        ((PFVI)e->f)(o, YAW(self->obj));
                    } else if (!lib_strcasecmp(name, D_003D8630)) {
                        V3 *q, *p;

                        S(0x00) = *POS(b);
                        q = POS(self->obj);
                        p = POS(b);
                        v3set(&S(0x10), q->x - p->x, q->y - p->y, 0.0f);
                        S(0x20) = *v3norm(&S(0x10));
                        v3scale(&S(0x20), &S(0x10), 12.0f);
                        v3addto(&S(0x00), &S(0x20));
                        S(0x00).z += 20.0f;
                        SETPOS(b, &S(0x00));
                    }
                }
                {
                    char *c = vget(self->obj, 0x128);
                    struct VE *e = VENT(c, 0x20);

                    ((PFVV)e->f)(c + e->d, self->obj, t);
                }
                FUN_001ca4e8(self->obj, 1);
                w = D_006C2D60[self->obj->f368].w;
                if (is578(w)) {
                    FUN_001354e8(self->obj, self->f28);
                    FUN_001354e8(t, self->f28);
                } else if (w == 6) {
                    FUN_0013e030(self->obj);
                }
                lib_memset(l.buf, 0, 0x20);
                lib_sprintf(l.buf, D_003D8640, irand() % 3 + 1);
                if (l.buf[0]) {
                    void *snd = lump_get_entry(self->obj->res->f0, l.buf, 1);

                    if (snd) {
                        S(0x20) = *POS(self->obj);
                        FUN_001a4640(snd, &S(0x20), 1.0f);
                    }
                }
            } else {
                setstate(self->obj, 0);
            }
        }
        if (self->obj->pool.flags & 0x400) {
            {
                /* pool.slot[n - 1].flags; indexado pelo objeto */
                char *o = (char *)self->obj + (self->obj->pool.n - 1) * sizeof(struct Slot);

                ((struct Ent *)o)->pool.slot[0].flags &= 0xFFFB;
            }
            if (self->f24 || self->f28 == 2) {
                FUN_00106a88(0.0f, &self->obj->pool, self->obj->res->f10C, 0x803);
                self->state = 2;
            } else {
                FUN_00106938(&self->obj->pool, self->obj->res->f114, 0x802, 0.02f, 0.2f);
                self->state = 3;
            }
        }
        break;
    }
    case 2: {
        s32 r = FUN_001c8be8(self->obj, 1.0f);
        FUN_001c5478(self->obj, 5, in, 0);
        if (r & 0x10) {
            FUN_00106938(&self->obj->pool, self->obj->res->f114, 0x802, 0.02f, 0.2f);
            self->state = 3;
        }
        break;
    }
    case 3: {
        s32 r;
        f32 k = 1.5f;

        if (self->f28 == 2)
            k = 0.99f;
        r = FUN_001c8be8(self->obj, k);
        FUN_001c5478(self->obj, 5, in, 0);
        if (r & 0x10) {
            if (self->h14) {
                struct Ent *o = self->h14->w;
                struct Door *d;

                CAST(d, o, Breakable_type)
                if (d) {
                    if (isopen(d))
                        FUN_0026d478(d, 1);
                }
                FUN_001ca520(self->obj);
                FUN_001cc6b8(self->obj);
            }
        }
        if (r & 0x20) {
            setstate(self->obj, 0);
            self->obj->f82C = self->f28;
        }
        break;
    }
    }
}
