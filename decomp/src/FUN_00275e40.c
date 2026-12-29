/* FUN_00275e40: reação de um personagem controlado pela IA ao dano: desconta a vida, vira para quem bateu,
 * solta os efeitos do material (flags em 0x1D0) e, na morte, os pedaços. Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void *f; } VE;
typedef struct Obj Obj;

typedef struct Ref { s32 _00[3]; s32 alive; } Ref;
typedef struct Handle { Ref *ref; } Handle;

typedef struct Hit {
    s32 _00;
    Handle from;    /* 0x04 */
    f32 damage;     /* 0x08 */
    s32 _0C;
    s32 kind;       /* 0x10 */
} Hit;

struct Obj {
    VE *vt;
    s16 yaw;        /* 0x04 */
    char _06[0x1A];
    char link[0x88]; /* 0x20 */
    char pool[0x108]; /* 0xA8 */
    s16 state;      /* 0x1B0 */
    char _1B2[0x1E];
    s64 flags;      /* 0x1D0 */
    char _1D8[8];
    f32 life;       /* 0x1E0 */
    char _1E4[0x1E];
    s16 turn;       /* 0x202 */
    Handle enemy;   /* 0x204 */
    char _208[8];
    s32 hitTime;    /* 0x210 */
    char _214[0x34];
    s16 f248;
};

extern char D_003E3A30[];
extern char D_003F9718[];
extern u32 D_003F7280;
extern s32 D_003F7360;
extern struct { s32 n; } D_003F736C;
extern s8 D_003F7D52;
extern s32 D_003F85F8;
extern char D_006C7918[];

extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern void floor_sprite_add_rotated(BYREF(V3), s16, s32, s32, s32, f32);
extern void FUN_001509a0(u32, V3 *, V3 *);
extern void FUN_00157498(void *, void *, void *, BYREF(V3), s16, s32, f32, f32);
extern void list_free_all(void *);
extern void FUN_00174bc8(void *, void *, void *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern u32 FUN_00188c60(void *);
extern void FUN_00188cc0(void *, V3 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void *handle_target(void *);
extern s32 FUN_00276a90(void *);
extern void FUN_00278078(s32, BYREF(V3), void *, f32);
extern s32 lib_sprintf(char *, const char *, ...);

#define VENT(o, off) ((VE *)((char *)(o)->vt + (off)))
#define VC(T, o, off) ((T)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d)
#define VC1(T, o, off, a) ((T)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d, a)

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef V3 *(*PFV)(void *);
typedef void (*PFI)(void *, s32);
typedef void (*PFH)(void *, Hit *);

static inline V3 *getpos(Obj *o) { return VC(PFV, o, 8); }
static inline void *skel(Obj *o) { Obj *m = (Obj *)VC(PFP, o, 0x138); return VC(PFP, m, 0x10); }
static inline void setstate(Obj *o, s32 n) { VC1(PFI, o, 0x188, n); }

static inline s32 valid(Handle *h)
{
    s32 r = 0;
    if (h->ref)
        r = h->ref->alive != 0;
    return r;
}

static inline void setref(Handle *h, Obj *o)
{
    list_free_all(h);
    FUN_00174bc8(h, o->link, o);
}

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

static inline void v3copy(V3 *r, const V3 *a) { *r = *a; }
static inline u32 rnd(void)
{
    D_003F7280 = D_003F7280 * 0x19660D + 0x3C6EF35F;
    return D_003F7280 >> 16;
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void rndsphere(V3 *v)
{
    v3set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * rndf() - 1.0f;
        v->y = 2.0f * rndf() - 1.0f;
        v->z = 2.0f * rndf() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

void Creature_v30(Obj *self, Hit *hit)
{
    V3 pos;
    V3 v;
    union {
        char name[64];
        struct { V3 w; f32 pad; V3 up; } s;
    } u;

    if (!FUN_00276a90(self) && !(self->flags & ((s64)0x100000000)) && !(self->life <= 0.0f)) {
        Obj *who = 0;
        f32 damage;
        s32 kind;

        {
            Obj *st = (Obj *)VC(PFP, self, 0x150);
            VC1(PFH, st, 0x48, hit);
        }
        damage = hit->damage;
        kind = hit->kind;
        if (valid(&hit->from))
            who = handle_target(&hit->from);
        if (D_003F85F8 == 1) {
            pos = *getpos(self);
            FUN_00278078(0, BYREF_ARG(pos), self, 600.0f);
        }
        self->f248 = 0x7FFF;
        self->life -= damage;
        self->hitTime = D_003F736C.n;
        if (who) {
            f32 dx = getpos(self)->x - getpos(who)->x;
            f32 dy = getpos(self)->y - getpos(who)->y;
            self->turn = 0x4000 - FUN_00142d70(dx, dy);
            setref(&self->enemy, who);
        }

        if (damage > 0.0f && (kind & 7)) {
            f32 zero;
            V3 *p = getpos(self);
            zero = 0.0f;
            v3set(&v, zero, zero, VC(PFF, self, 0x38) * 0.5f);
            v3add(&pos, p, &v);
            if (self->flags & 0x80) {
                v.z = 0.0f;
                FUN_001509a0(11, &pos, &v);
            } else if (self->flags & 0x100) {
                v3set(&v, 0.0f, 0.0f, 0.0f);
                FUN_001509a0(2, &pos, &v);
            } else if (self->flags & 0x200) {
                V3 a, b, t, r;
                s32 i;

                lib_sprintf(u.name, D_003E3A30);
                FUN_001a43f8(lump_get_entry(D_003F9718, u.name, 1), self, 1.0f);
                i = 49;
                v3set(&v, 0.0f, 0.0f, 0.0f);
                v3set(&a, 0.0f, 0.0f, 0.0f);
                v3set(&b, 0.0f, 0.0f, 0.0f);
                {
                    void *m = skel(self);
                    t = *getpos(self);
                    FUN_0017e2c0(m, BYREF_ARG(t), self->yaw, self->pool, 0, &a, 0, 1.0f);
                }
                {
                    void *m = skel(self);
                    t = *getpos(self);
                    FUN_0017e2c0(m, BYREF_ARG(t), self->yaw, self->pool, 1, &b, 0, 1.0f);
                }
                v3set(&v, (a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f, (a.z + b.z) * 0.5f);
                v3set(&t, 0.0f, 0.0f, 0.0f);
                v3set(&r, 0.0f, 0.0f, 0.0f);
                t.x = FUN_00142c98(self->yaw) * 10.0f;
                t.y = FUN_00142d50(self->yaw) * 10.0f;
                t.z = 10.0f;
                do {
                    FUN_00188cc0(self, &r);
                    r.x *= 5.0f;
                    r.y *= 5.0f;
                    r.z *= 5.0f;
                    v3add(&t, &t, &r);
                    particle_add(D_006C7918, &v, &t, 0.0f);
                } while (--i >= 0);
            } else if (self->flags & 0x20) {
                v3set(&v, 0.0f, 0.0f, 0.0f);
                FUN_001509a0(3, &pos, &v);
            } else if (self->flags & 0x10) {
                v3set(&v, 0.0f, 0.0f, 0.0f);
                FUN_001509a0(9, &pos, &v);
            } else if ((D_003F7360 > 0 || D_003F7D52) && (self->flags & 0x400)) {
                v3set(&v, zero, zero, zero);
                FUN_001509a0(1, &pos, &v);
            }
        }

        if (self->life <= 0.0f) {
            if ((kind & 8) && skel(self)) {
                void *m = skel(self);
                pos = *getpos(self);
                FUN_00157498(self, m, self->pool, BYREF_ARG(pos), self->yaw, 0, VC(PFF, self, 0x78), VC(PFF, self, 0x88));
            } else if (!(self->flags & 0x40001) && (kind & 0x400) && (kind & 0x1F0000) &&
                       ((self->flags & 0x30) || ((self->flags & 0x400) && D_003F7360 > 0 && !D_003F7D52))) {
                pos = *getpos(self);
                if (D_003F7360 > 0) {
                    s32 i;

                    if (self->flags & 0x20)
                        floor_sprite_add_rotated(BYREF_ARG(pos), rnd(), (rnd() & 1) + 4, 0, 0, 44.0f);
                    else if (self->flags & 0x10)
                        floor_sprite_add_rotated(BYREF_ARG(pos), rnd(), (rnd() & 1) + 7, 0, 0, 44.0f);
                    else
                        floor_sprite_add_rotated(BYREF_ARG(pos), rnd(), (rnd() & 1) + 1, 0, 0, 44.0f);
                    for (i = 0; i < 3; i++) {
                        rndsphere(&u.s.w);
                        v3copy(&v, &u.s.w);
                        v3scale(&v, &v, 10.0f);
                        v3set(&u.s.up, 0.0f, 0.0f, 36.0f);
                        v3add(&u.s.w, &pos, &u.s.up);
                        v3add(&v, &v, &u.s.w);
                        if (self->flags & 0x10) {
                            v3set(&u.s.w, 0.0f, 0.0f, 0.0f);
                            FUN_001509a0(9, &v, &u.s.w);
                        } else if (self->flags & 0x20) {
                            v3set(&u.s.w, 0.0f, 0.0f, 0.0f);
                            FUN_001509a0(3, &v, &u.s.w);
                        } else {
                            v3set(&u.s.w, 0.0f, 0.0f, 0.0f);
                            FUN_001509a0(1, &v, &u.s.w);
                        }
                    }
                }
                FUN_00188fd0(self, actor_get_flags(self) | 0x4200000);
                self->flags |= 0x40000000;
            }
        }

        if (damage > 0.0f && self->life > 0.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
            if (!(kind & 0x200000) && self->state != 18 &&
                ((((s32)self->flags ^ 1) & 1) || (D_003F85F8 < 2 && (FUN_00188c60(self) & 1)))) {
                if ((kind & 0x10E0000) || FUN_00188c60(self) % 3 == 0)
                    setstate(self, 18);
            }
        } else if (self->life <= 0.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x2800200);
            setstate(self, 20);
        }
    }
}
