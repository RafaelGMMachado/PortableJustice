/* FUN_002b6ff8: reacao de um objeto solto a uma colisao: para ou freia a velocidade, calcula o dano da pancada, avisa o
 * outro objeto, quebra o proprio e treme a camera. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 a, b; } Key;
struct VE { s16 d; s16 i; void *f; };

/* objeto do cenario ou personagem */
struct Ent {
    char *vt;               /* 0x000 */
    char p4[0x28];
    char *name;             /* 0x02C */
};
struct H { char p0[0xC]; struct Ent *w; };
struct Hit {
    struct Ent *obj;        /* 0x00 */
    s32 flags;              /* 0x04: 3 = lados, 4 = chao */
    struct H *other;        /* 0x08 */
    s32 out;                /* 0x0C */
    s32 f10;                /* 0x10 */
};
struct Self {
    char *vt;               /* 0x00 */
    V3 vel;                 /* 0x04 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVI)(void *, s32);
typedef s32 (*PFM)(void *, Key *, Key *, Key *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define RADIUS(o) vflt(o, 0x28)
#define LEVEL(o) vint(o, 0x48)

extern f32 sqrtf(f32);
#ifdef __mips__
extern void floor_sprite_add_rotated(V3, s16, s32, s32, s32, f32);
#else
extern void floor_sprite_add_rotated(BYREF(V3), s16, s32, s32, s32, f32);
#endif
extern void gads_manager_create(void);
extern void FUN_0015ead0(s32, f32);
#ifdef __mips__ /* a ordem antiga é a que dá o escalonamento original; os registradores são os mesmos */
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#define HURT(a, b, amt, kind) FUN_00163408(a, b, amt, amt, kind, 0, 0, 0, 0)
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#define HURT(a, b, amt, kind) FUN_00163408(amt, amt, a, b, kind, 0, 0, 0, 0)
#endif
extern s64 actor_get_flags(void *);
extern Key *string_key_make(Key *, char *);
#ifdef __mips__
extern void FUN_001ade60(V3 *, f32, void *, void *, s32);
#else
extern void FUN_001ade60(V3 *, void *, void *, s32, f32);
#endif
extern struct Ent *handle_target(struct H **);
extern f64 lib_fptodp(f32);
extern void debug_print(s32, char *, ...);

extern u32 D_003F7278;
extern f32 D_003F737C;
extern char **D_003F7540;
extern char D_003E5EF8[], D_003E5F08[], D_003F9A08[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline f32 v3len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }
static inline f32 fmin_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}
static inline s32 valid(struct H **h)
{
    s32 r = 0;

    if (*h)
        r = (*h)->w != 0;
    return r;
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
static inline u32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
/* os trechos dividem a mesma regiao da pilha (CODEGEN_MAP C34) */
union Locals {
    struct { V3 v; f32 pad; } s[7];
    struct { Key k; s32 pad[2]; } k[7];
};
#define S(off) (l.s[(off) >> 4].v)
#define K(off) (&l.k[(off) >> 4].k)

/* quebra o objeto com o dano da pancada (ou com a vida que ele tem) */
#define BREAK_OBJ { \
    if (!(vint(self, 0x58) & 4) && ((!heavy && vint(vget(o, 0x130), 0x48)) || (vint(self, 0x58) & 1))) { \
        { \
            struct VE *e_ = VENT(self, 0x60); \
            char *self_ = (char *)self + e_->d; \
            ((PFVI)e_->f)(self_, vint(self, 0x58) & 0xFE); \
        } \
        if (has) \
            amt = fmin_(v3len(&S(0x00)), amt); \
        else \
            amt = vflt(vget(o, 0x148), 0x48); \
        { \
            char *name_ = o->name; \
            FUN_00380ec0(0x80, D_003E5F08, name_, FUN_00345a88(amt)); \
        } \
        HURT(o, other, amt, 0); \
    } }

void StandardExternalForce_v4(struct Self *self, struct Hit *hit)
{
    union Locals l;
    struct Ent *o;
    struct Ent *other;
    s32 heavy;
    s32 hurt;
    f32 g;

    if (hit->f10 && (hit->flags & 8))
        return;

    o = hit->obj;
    heavy = 0;
    hurt = 0;
    other = 0;
    S(0x00) = self->vel;
    g = D_003F737C * 0.25f;
    if (valid(&hit->other))
        other = handle_target(&hit->other);
    if (other && (actor_get_flags(other) & ((s64)0x8000 << 17)) && (actor_get_flags(o) & ((s64)0x8000 << 17)))
        heavy = LEVEL(o) >= LEVEL(other);

    if (hit->flags & 3) {
        if (S(0x00).x * S(0x00).x + S(0x00).y * S(0x00).y > 57600.0f) {
            hurt = 1;
            hit->out |= 2;
        }
        if (!heavy) {
            v3set(&S(0x10), 0.0f, 0.0f, fmin_(self->vel.z, 0.0f));
            self->vel = S(0x10);
        }
    }
    if (hit->flags & 4) {
        if (S(0x00).z < -g && S(0x00).x * S(0x00).x + S(0x00).y * S(0x00).y > g * g) {
            hit->out |= 1;
            hurt = 1;
            if (!heavy) {
                v3set(&S(0x10), 0.0f, 0.0f, 0.0f);
                self->vel = S(0x10);
            }
        }
        if (!heavy) {
            v3set(&S(0x10), self->vel.x, self->vel.y, 0.0f);
            self->vel = S(0x10);
            if ((self->vel.x != 0.0f || self->vel.y != 0.0f) && !(actor_get_flags(o) & 0x200000)) {
                v3mul(&self->vel, 0.95f);
                if (self->vel.x * self->vel.x + self->vel.y * self->vel.y < 4.0f) {
                    v3set(&S(0x10), 0.0f, 0.0f, 0.0f);
                    self->vel = S(0x10);
                }
            }
        }
    }
    if (hurt && !(actor_get_flags(o) & 0x200000)) {
        f32 amt = 0.0f;
        s32 has = QUERY(0x78, K(0x10), K(0x20), K(0x30), D_003E5EF8, o->name, D_003F9A08);

        if (has) {
            char *name = o->name;

            amt = (f32)query(0x58, K(0x40), K(0x50), K(0x60), D_003E5EF8, name, D_003F9A08);
            if (other && (actor_get_flags(other) & 0x100000))
                amt *= 0.5f;
        }
        if (other) {
            u32 kind = LEVEL(o) >= LEVEL(other) ? 0x8000000 : 0x4000000;

            if (!(vint(self, 0x58) & 4) && vint(vget(o, 0x130), 0x48) && amt > 0.0f)
                HURT(other, o, amt, kind);
            BREAK_OBJ
            {
                V3 *p = POS(o);

#ifdef __mips__
                FUN_001ade60(p, RADIUS(o), o, other, 1);
#else
                FUN_001ade60(p, o, other, 1, RADIUS(o));
#endif
            }
        } else {
            BREAK_OBJ
        }
        if (hit->flags == 4) {
            V3 *a = POS(o);
            V3 *b = POS(o);
            f32 r;

            v3set(&S(0x10), a->x, b->y, vflt(vget(o, 0x138), 0x80));
            r = RADIUS(o) + 12.0f + (f32)((s32)irand() % (s32)RADIUS(o));
            if (r < 24.0f)
                r = 24.0f;
            if (r > 100.0f)
                r = 100.0f;
#ifdef __mips__
            floor_sprite_add_rotated(S(0x10), irand(), 5, 0, 0, r);
#else
            floor_sprite_add_rotated(BYREF_ARG(S(0x10)), irand(), 5, 0, 0, r);
#endif
        }
        FUN_0015ead0(0, (f32)(LEVEL(o) + 1) * 5.0f);
    }
}
