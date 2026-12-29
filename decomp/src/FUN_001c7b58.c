/* FUN_001c7b58: golpe de um personagem em outro: confere a linha de visão, ajusta e aplica o dano, solta o efeito e, às
 * vezes, uma fala. Devolve se a vida mudou. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Ent { char *vt; s16 yaw; char p6[0x362]; s32 id; };
struct Slot { s32 kind; char p4[0x4C]; s32 f50; s32 lo; s32 hi; char p5C[0x5C]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern char *D_003A9D88[];
extern u32 D_003F7278;
extern void *D_003F7368;
extern char D_003F87D8[];
extern char D_004C0120[];
extern struct Slot D_006C2D60[];

extern s32 FUN_00111718(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern f32 FUN_00166388(void);
extern s32 FUN_00167d10(void);
extern void *lump_get_entry(char *, char *, s32);
extern s64 actor_get_flags(void *);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001ad6f8(V3 *, s32, s32, s32, s32, u32, f32);
#ifdef __mips__
extern f32 FUN_001bc138(void *, V3 *, V3 *, f32, s32);
#else
extern f32 FUN_001bc138(void *, V3 *, V3 *, s32, f32);
#endif
extern s32 FUN_001ca4f0(void *);
extern void *handle_target(void *);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern char GameObject_type[];
extern char BreakableCar_type[];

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
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline s32 iround(f32 x) { return (s32)(x >= 0.0f ? x + 0.5f : x - 0.5f); }
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline void *dcast(void *p)
{
    struct VE *e;

    if (!p)
        return 0;
    e = VENT(p, 0);
    return lib_dynamic_cast(e->f, BreakableCar_type, 1, (char *)p + e->d, GameObject_type, p);
}
static inline f32 life(struct Ent *o) { return vflt(vget(o, 0x148), 0x58); }

s32 FUN_001c7b58(struct Ent *me, struct Ent *who, u32 flags, f32 scale, V3 *at)
{
    union {
        struct { V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5; V3 g; f32 p6; V3 h;
            f32 p7;
            V3 i;
            f32 p8;
            V3 j;
            f32 p9;
            V3 k;
        }
        s;
        struct { V3 pos; f32 p0; V3 d; } r;
    } u;
    struct Slot *sl = &D_006C2D60[me->id];
    s32 lo, hi, r, ok;
    u32 kind;
    f32 before;

    if (actor_get_flags(me) & 8)
        return 0;
    if (scale == 0.0f) {
        {
            V3 *p = POS(me);

            v3set(&u.s.b, 0.0f, 0.0f, 36.0f);
            v3add(&u.s.a, p, &u.s.b);
        }
        {
            V3 *p = POS(who);

            v3sub(&u.s.c, p, POS(me));
        }
#ifdef __mips__
        if (FUN_001bc138(D_003F7368, &u.s.a, &u.s.c, 1.0f, 0) >= 0.0f) {
#else
        if (FUN_001bc138(D_003F7368, &u.s.a, &u.s.c, 0, 1.0f) >= 0.0f) {
#endif
            v3set(&u.s.d, 0.0f, 0.0f, 1.0f);
            {
                V3 *p = POS(who);
                f32 h = vflt(who, 0x38);

                u.s.h = u.s.d;
                v3scale(&u.s.g, &u.s.h, h);
                v3add(&u.s.f, p, &u.s.g);
            }
            {
                V3 *p = POS(me);
                f32 h = vflt(me, 0x38);

                u.s.k = u.s.d;
                v3scale(&u.s.j, &u.s.k, h);
                v3add(&u.s.i, p, &u.s.j);
            }
            v3sub(&u.s.e, &u.s.f, &u.s.i);
            {
                V3 *p = POS(me);

                v3set(&u.s.g, 0.0f, 0.0f, 36.0f);
                v3add(&u.s.f, p, &u.s.g);
            }
#ifdef __mips__
            if (FUN_001bc138(D_003F7368, &u.s.f, &u.s.e, 1.0f, 0) >= 0.0f)
#else
            if (FUN_001bc138(D_003F7368, &u.s.f, &u.s.e, 0, 1.0f) >= 0.0f)
#endif
                return 0;
        }
    }
    kind = 1;
    if (scale != 0.0f) {
        sl->lo = iround(sl->lo * scale);
        sl->hi = iround(sl->hi * scale);
    }
    lo = sl->lo;
    hi = sl->hi;
    if (FUN_00111718(D_004C0120)) {
        hi = (s32)(vflt(vget(who, 0x148), 0x48) / FUN_00166388() + 10.0f);
        lo = hi;
        sl->f50 = (s32)(vflt(vget(who, 0x148), 0x48) / FUN_00166388() + 10.0f);
    }
    if (!(flags & 0x7C1F0000))
        kind |= 0x4000000;
    r = 0;
    before = life(who);
    ok = FUN_00163408((f32)lo, (f32)hi, who, me, kind | flags, 0, 0, 0, at);
    if (before != life(who))
        r = 1;
    if (ok) {
    v3set(&u.r.pos, 0.0f, 0.0f, 0.0f);
    v3set(&u.r.d, 0.0f, 0.0f, 0.0f);
    u.r.d.x = FUN_00142c98(me->yaw);
    u.r.d.y = FUN_00142d50(me->yaw);
    u.r.d.z = 0.0f;
    u.r.pos.x = POS(me)->x + u.r.d.x * 40.0f;
    u.r.pos.y = POS(me)->y + u.r.d.y * 40.0f;
    u.r.pos.z = POS(me)->z + 50.0f;
    if (D_006C2D60[me->id].kind == 3 && FUN_00167d10() == 11 && FUN_001ca4f0(me) <= 0)
        FUN_001ad6f8(&u.r.pos, 20, 0, vint(who, 0x58), vint(who, 0x68), 0, 5.0f);
    else if (D_006C2D60[me->id].kind == 11 && FUN_001ca4f0(me) <= 0)
        FUN_001ad6f8(&u.r.pos, 21, 0, vint(who, 0x58), vint(who, 0x68), 0, 5.0f);
    else
        FUN_001ad6f8(&u.r.pos, 1, 0, vint(who, 0x58), vint(who, 0x68), 0, 5.0f);
    if (FUN_001ca4f0(me) == 1) {
        char *name = D_003A9D88[(s32)rnd() % 5];

        if (dcast(handle_target(vget(vget(me, 0x128), 0x18))))
            FUN_001a4640(lump_get_entry(D_003F87D8, name, 1), &u.r.pos, 1.0f);
    }
    return r;
    }
    return 0;
}
