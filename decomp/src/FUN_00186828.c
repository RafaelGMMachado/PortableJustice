#include "../include/function_names.h"
asm(".extern D_003F7D88, 8");
asm(".extern D_003F7DC8, 4");
asm(".extern D_003F7D98, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };
struct VT0 { s16 off; s16 pad; void *ti; };
struct Tab { s32 w; char p[0xB4]; };

struct Obj {
    char *vt;       /* 0x00 */
    char p4[0x28];
    void *f2C;      /* 0x2C */
    char p30[0x338];
    s32 f368;       /* 0x368 */
    char p36C[0x70];
    s32 f3DC;       /* 0x3DC */
    char p3E0[0x27];
    u8 b407;        /* 0x407 */
    char p408[0x37C];
    s32 f784;       /* 0x784 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })
#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI1)(void *, void *);
typedef void (*PFV1)(void *, void *);
typedef void (*PFV2)(void *, s32, void *);
typedef void (*PFVF)(void *, f32);

extern s64 actor_get_flags(void *);
extern void *handle_target(void *);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
#ifdef __mips__
extern s32 FUN_00188228(f32, V3 *, V3 *, s32, s32, s32);
#else
extern s32 FUN_00188228(V3 *, V3 *, s32, s32, s32, f32);
#endif
extern void FUN_00182890(V3 *, V3 *, void **, s32);
extern s32 FUN_001865c8(void *, void *, f32 *);
extern s32 FUN_00186538(void *, void *, f32 *);
extern s32 FUN_001864b8(void *, void *, f32 *, s32);
extern s32 FUN_00186448(void *, void *, f32 *);
extern f32 FUN_001b59c8(s32, void *);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern f32 world_ground_height(s32, V3 *, f32);
extern void debug_print(s32, ...);
extern void FUN_00182110(void *);

extern char Player_type[];
extern char GameObject_type[];
extern char D_003D1CA8[];
extern struct Tab D_006C2D60[];
extern s8 D_003F758D;
extern s32 D_003F7368;
extern s64 D_003F7D88;
extern s32 D_003F7DC8;
extern f32 D_003F7D98;

#define FL(o) FUN_00188fc8(o)
#define VCALLF(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })
#define B18 (((s64)0x8000) << 18)
#define B25 (((s64)0x8000) << 25)
#define NEG (-100000.0f)

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void *hget(void *h)
{
    return handle_target(h);
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline struct Obj *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return lib_dynamic_cast(vt->ti, Player_type, 1, p + vt->off, GameObject_type, p);
}

s32 FUN_00186828(struct Obj *self, V3 *vel, struct Obj *other, s32 flag, struct Obj **outHit, s32 dry)
{
    f32 best;
    V3 v;
    V3 w;
    V3 lo, hi;
    void *list[64];
    s32 res;
    s32 fl;
    s32 i;
    f32 z0;
    f32 f20;
    struct Obj *item;
    s32 r;

    best = NEG;
    v = *vel;
    z0 = ((V3 *)VCALL(PFP, self, 0x8))->z;
    v.x *= 0.016666668f;
    v.y *= 0.016666668f;
    v.z *= 0.016666668f;
    res = 0;
    if (0.001f < v.x * v.x + v.y * v.y + v.z * v.z) {
        fl = 1;
        if (FL(self) & 0x100000)
            fl = 5;
        else if (!(FL(self) & B18))
            fl = 3;
        if (D_003F758D) {
            if (FL(self) & 0x100000) {
                struct Obj *c = dcast((char *)self);
                s32 a3 = 0, a2, b;
                if (c)
                    a3 = c->f3DC != 0;
                a2 = 0;
                if (D_006C2D60[c->f368].w == 2 || ((c->b407 ^ 1) & 1))
                    a2 = 1;
                {
                    s32 t;

                    b = (!a3 && (t = c->f784 ^ 6) != 0) || a2;
                }
                if (b)
                    fl |= 8;
            } else {
                if (!(VCALL(PFI, VCALL(PFP, VCALL(PFP, self, 0x120), 0x38), 0x40) & 2)) {
                    if (!VCALL(PFI, VCALL(PFP, self, 0x130), 0x48))
                        fl |= 8;
                }
            }
        } else {
            V3 *p = VCALL(PFP, self, 0x8);
            f32 d = VCALL(PFF, VCALL(PFP, self, 0x138), 0x80);
            if (2.0f < p->z - d)
                fl |= 8;
        }
        {
            V3 *p = VCALL(PFP, self, 0x8);
            w = *p;
#ifdef __mips__
            if (FUN_00188228(VCALL(PFF, self, 0x28), &w, &v, fl, 0, 0)) {
#else
            if (FUN_00188228(&w, &v, fl, 0, 0, VCALL(PFF, self, 0x28))) {
#endif
                res = 1;
                if (!dry)
                    VCALL2(PFV2, self, 0xD0, 1, 0);
            }
            VCALL1(PFV1, self, 0x10, &w);
        }
        if (!(FL(self) & 0x200)) {
#define PX(m) (((V3 *)VCALL(PFP, self, 0x8))->m)
#define R28 VCALL(PFF, self, 0x28)
            v3set(&lo, PX(x) - R28, PX(y) - R28, PX(z) - 1000.0f);
            v3set(&hi, PX(x) + R28, PX(y) + R28, PX(z) + 1000.0f);
            {
                s64 saved = D_003F7D88;
                D_003F7D88 = saved | 0x200;
                if (flag)
                    D_003F7D88 |= 0x1C00080000;
                FUN_00182890(&lo, &hi, list, 0x40);
                D_003F7D88 = saved;
            }
            i = 0;
            if (list[0]) {
                do {
                    item = list[i];
                    if (item != self) {
                        if (VCALL(PFI, VCALL(PFP, self, 0x130), 0x48) && hget(VCALL(PFP, VCALL(PFP, self, 0x130), 0x30)) == item)
                            goto next;
                        if (VCALL(PFI, VCALL(PFP, item, 0x130), 0x48) && hget(VCALL(PFP, VCALL(PFP, item, 0x130), 0x30)) == self)
                            goto next;
                        if (item != other) {
                            if (VCALL1(PFI1, self, 0xC8, item))
                                goto next;
                            if (VCALL1(PFI1, item, 0xC8, self))
                                goto next;
                            if ((FL(self) & 0x2000) && (FL(item) & 0x2000))
                                r = FUN_001865c8(self, item, &best);
                            else if (FL(self) & 0x2000)
                                r = FUN_00186538(self, item, &best);
                            else if (FL(item) & 0x2000)
                                r = FUN_001864b8(self, item, &best, 0);
                            else {
                                V3 *a = VCALL(PFP, self, 0x8);
                                V3 *b = VCALL(PFP, item, 0x8);
                                if (b->z + VCALL(PFF, item, 0x38) < a->z)
                                    goto next;
                                b = VCALL(PFP, item, 0x8);
                                a = VCALL(PFP, self, 0x8);
                                if (a->z + VCALL(PFF, self, 0x38) < b->z)
                                    goto next;
                                r = FUN_00186448(self, item, &best);
                            }
                            if (r & 2) {
                                if (!(FL(self) & 8)) {
                                    if (!dry)
                                        VCALL2(PFV2, item, 0xD0, 10, self);
                                }
                                if (!dry)
                                    VCALL2(PFV2, self, 0xD0, r | (res & 4), item);
                                if (outHit)
                                    *outHit = item;
                            }
                            res |= r;
                        }
                    }
                next:
                    i++;
                } while (list[i]);
            }
        }
        if (!dry) {
            f32 r28 = VCALL(PFF, self, 0x28) * 0.5f;
            f20 = fmax_s(6.0f, r28);
            if (D_003F7DC8) {
                VCALLF(PFVF, VCALL(PFP, self, 0x138), 0x88, FUN_001b59c8(D_003F7368, self));
            } else {
                VCALLF(PFVF, VCALL(PFP, self, 0x138), 0x88, ({ lo = *(V3 *)VCALL(PFP, self, 0x8); FUN_001b5610(D_003F7368, &lo, f20); }));
            }
            if (VCALL(PFF, VCALL(PFP, self, 0x138), 0x80) < NEG) {
                VCALLF(PFVF, VCALL(PFP, self, 0x138), 0x88, ({ lo = *(V3 *)VCALL(PFP, self, 0x8); world_ground_height(D_003F7368, &lo, f20); }));
            }
        }
    }
    if (v.z < 0.0f) {
        f20 = VCALL(PFF, VCALL(PFP, self, 0x138), 0x80);
        if (f20 < best)
            f20 = best;
        if (z0 + v.z - 0.01f <= f20) {
            if (!(FL(self) & B25)) {
                VCALLF(PFV1, self, 0x10, ({ v3set(&w, PX(x), PX(y), f20); &w; }));
                if (!dry)
                    VCALL2(PFV2, self, 0xD0, 4, 0);
                res |= 4;
            }
        }
    }
    if (!dry && !(FL(self) & 0x100000)) {
        if (((V3 *)VCALL(PFP, self, 0x8))->z < D_003F7D98) {
            debug_print(0x80, D_003D1CA8, self->f2C);
            FUN_00182110(self);
        }
    }
    return res;
}
