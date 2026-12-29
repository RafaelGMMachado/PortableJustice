/* FUN_001dc660: testa se o personagem consegue chegar ao ponto de uso do objeto a frente: anda ate la, mede o
 * erro e volta. Devolve o objeto ou 0. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

/* objeto do cenario ou personagem */
struct Ent {
    char *vt;               /* 0x000 */
    char p4[0x3F0];
    s32 f3F4;               /* 0x3F4 */
};
struct Self { struct Ent *obj; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define SETPOS(o, p) VCALL1(PFV, o, 0x10, p)
#define YAW(o) vint(o, 0x18)
#define RADIUS(o) vflt(o, 0x28)

extern f32 sqrtf(f32);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);
extern struct Ent *FUN_001dd478(struct Self *, V3 *, s32, V3 *, V3 *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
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

struct Ent *FUN_001dc660(struct Self *self)
{
    V3 dst, dir, a, b, c, d, e, f;
    struct Ent *t;
    f32 r, az;

    v3set(&dst, 0.0f, 0.0f, 0.0f);
    v3set(&dir, 0.0f, 0.0f, 0.0f);
    a = *POS(self->obj);
    t = FUN_001dd478(self, &a, YAW(self->obj), &dst, &dir);
    if (!t)
        return 0;
    if (self->obj->f3F4)
        return 0;
    {
        f32 x = -dir.x * RADIUS(self->obj);
        f32 y = -dir.y * RADIUS(self->obj);

        v3set(&b, x, y, 0.0f);
    }
    v3sub(&a, &dst, &b);
    dst = a;
    a = *POS(self->obj);
    r = RADIUS(self->obj) * 2.0f;
    v3sub(&c, &dst, &a);
    if (sqrtf(c.x * c.x + c.y * c.y) >= r)
        return 0;
    c = *POS(self->obj);
    v3sub(&e, &dst, &c);
    v3scale(&d, &e, 60.0f);
    FUN_00186828(self->obj, &d, 0, 0, 0, 1);
    d = *POS(self->obj);
    SETPOS(self->obj, &c);
    v3sub(&f, &d, &dst);
    az = fabs_reg(f.z);
    if (f.x * f.x + f.y * f.y > 1.0f || az > 6.0f)
        return 0;
    return t;
}
