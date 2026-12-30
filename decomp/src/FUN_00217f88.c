/* FUN_00217f88: atualizacao por quadro de um projetil teleguiado (persegue o heroi ou o alvo travado, solta
 * particulas e explode). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"
asm(".extern D_003F8C30, 4");

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 delta; s16 pad; void *fn; } VEntry;
struct Ref { u8 pad[0xC]; void *obj; };
typedef struct { struct Ref *p; } Handle;

typedef struct {
    VEntry *vt;
    u8 pad004[0xA8 - 4];
    u8 fA8[0x260 - 0xA8];
    void **f260;
    u8 pad264[0x3E8 - 0x264];
    s32 f3E8;
    u8 pad3EC[0x784 - 0x3EC];
    s32 f784;
} Hero;

typedef struct {
    VEntry *vt;         /* 0x00 */
    u8 pad04[0x2C - 4];
    s32 f2C;
    u8 pad30[0x78 - 0x30];
    s32 maxLocks;       /* 0x78 */
    Handle hero;        /* 0x7C */
    Vec3 vel;           /* 0x80 */
    u8 pad8C[0x98 - 0x8C];
    Handle lock;        /* 0x98 */
    u8 pad9C[4];
    s32 locks;          /* 0xA0 */
    s32 homing;         /* 0xA4 */
    s32 hit;            /* 0xA8 */
    s32 age;            /* 0xAC */
    s32 lostAt;         /* 0xB0 */
    s32 fB4;
    s32 sound;          /* 0xB8 */
    s16 angle;          /* 0xBC */
    s32 explodeAt;      /* 0xC0 */
    u8 padC4[0xD4 - 0xC4];
    s32 stuck;          /* 0xD4 */
} Shot;

extern Vec3 D_004D5838;
extern s32 D_003F736C;
extern char *D_003F8C30;
extern char D_003DC950[];
extern char D_003DC9B0[];
extern s32 D_003FAC0C;
extern s32 D_003FAC28;
extern char D_006C5538[];
extern char D_006C5590[];

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(void *);
extern s32 FUN_001c8be8(void *, f32);
extern s32 FUN_00167d10(void);
extern void FUN_0017e2c0(void *, Vec3 *, s32, void *, s32, Vec3 *, s32, f32);
extern void FUN_00219840(Shot *, Vec3 *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a4038(s32);
extern void FUN_00182110(void *);
extern s32 FUN_001f48d8(void);
extern f64 lib_fptodp(f32) __attribute__((const));
extern f64 lib_dpadd(f64, f64) __attribute__((const));
extern f32 lib_dptofp(f64) __attribute__((const));
extern void face_sprite_add(Vec3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern Shot *FUN_001f4df0(void *, Vec3 *, Vec3 *, f32, f32, s32);
extern s32 debug_print(s32, char *, ...);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 lib_powf(f32, f32);
extern s32 FUN_0027b320(void *, Vec3 *, s32, TargetMask);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern Vec3 FUN_00188d68(void *);
extern void particle_add(char *, Vec3 *, Vec3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern f32 lib_sqrtf(f32);

static inline void V3Set(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void V3Sub(Vec3 *r, Vec3 *a, Vec3 *b) { V3Set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void V3Add(Vec3 *r, Vec3 *a, Vec3 *b) { V3Set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void V3Mul(Vec3 *r, Vec3 *a, f32 s) { V3Set(r, a->x * s, a->y * s, a->z * s); }
static inline void V3Neg(Vec3 *r, Vec3 *a) { V3Set(r, -a->x, -a->y, -a->z); }
static inline void V3AddTo(Vec3 *v, Vec3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void V3Scale(Vec3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline f32 V3Dot(Vec3 *a, Vec3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline f32 InvSqrt(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

/* normaliza no lugar e devolve a copia em ret (o retorno descartado do original) */
static inline void V3Normalize(Vec3 *v, Vec3 *ret) { V3Scale(v, InvSqrt(V3Dot(v, v))); *ret = *v; }

static inline f32 Sqrt(f32 x) {
    f32 r;
#ifdef __mips__
    __asm__("sqrt.s %0,%1" : "=f"(r) : "f"(x));
#else
    r = __builtin_sqrtf(x);
#endif
    if (r != r) r = lib_sqrtf(x);
    return r;
}

static inline s32 Valid(Handle *h) { s32 r = 0; if (h->p) r = h->p->obj != 0; return r; }
static inline s32 Empty(Handle *h) { s32 r = 0; if (!h->p || !h->p->obj) r = 1; return r; }

#define VCALL(T, o, n) (((T (*)(void *))(o)->vt[n].fn)((char *)(o) + (o)->vt[n].delta))
static inline Vec3 *Pos(Hero *o) { return VCALL(Vec3 *, o, 1); }

void TiaraProjectile_v23(Shot *self) {
    Vec3 aim, v10, v20, v30, v40, v50, v60, v70, v80, v90, vA0;
    Hero *hero;
    f32 dist;
    s32 n;
    s32 i;

    self->age++;
    hero = handle_target(&self->hero);
    if (hero->f784 == 12 || (actor_get_flags(hero) & 0x800000)) goto kill;
    if (hero->f3E8) FUN_001c8be8(hero, 1.0f);

    V3Set(&aim, 0.0f, 0.0f, 0.0f);
    if (Valid(&self->lock)) {
        Vec3 *p = Pos(handle_target(&self->lock));
        Hero *o = handle_target(&self->lock);

        V3Set(&v30, 0.0f, 0.0f, VCALL(f32, o, 7) * 0.75f);
        V3Add(&v20, p, &v30);
        V3Sub(&v10, &v20, VCALL(Vec3 *, self, 1));
        aim = v10;
    } else {
        aim = D_004D5838;
    }

    V3Set(&v10, 0.0f, 0.0f, 0.0f);
    {
        Hero *body = VCALL(Hero *, hero, 39);
        void *mtx = VCALL(void *, body, 2);
        s32 rot;

        v20 = *VCALL(Vec3 *, hero, 1);
        rot = VCALL(s32, hero, 3);
        FUN_0017e2c0(mtx, &v20, rot, hero->fA8, FUN_00167d10() == 11 ? 0 : 9, &v10, 0, 1.0f);
    }
    V3Sub(&v20, &v10, VCALL(Vec3 *, self, 1));
    if (self->homing == 0 && self->age > 90 && Empty(&self->lock)) self->homing = 1;

    dist = Sqrt(V3Dot(&v20, &v20));
    v40 = self->vel;
    V3Normalize(&v40, &v50);
    FUN_00219840(self, &v40);

    if (self->explodeAt == 0) {
        if (!(self->age > 180 || (dist < 120.0f && self->homing == 1))) goto fly;
        FUN_001a43f8(lump_get_entry(*hero->f260, D_003F8C30, 1), hero, 1.0f);
        FUN_001a4038(self->sound);
        *&self->sound = -1;
        self->explodeAt = D_003F736C + 3;
    }
    if (D_003F736C < self->explodeAt) {
        if (!(dist < 17.0f)) goto fly;
        ((void (*)(void *, Vec3 *))self->vt[2].fn)((char *)self + self->vt[2].delta, &v10);
        if (FUN_00167d10() != 11) return;
    }
    {
        Hero *body = VCALL(Hero *, hero, 39);
        ((void (*)(void *, s32))body->vt[9].fn)((char *)body + body->vt[9].delta, 0);
    }
kill:
    FUN_00182110(self);
    return;

fly:
    if (Empty(&self->lock) && self->fB4 > 0) {
        self->fB4 = 0;
        self->lostAt = D_003F736C;
    }

    if (FUN_001f48d8() && Valid(&self->lock)) {
        v50 = *Pos(handle_target(&self->lock));
        v50.z = lib_dptofp(lib_dpadd(lib_fptodp(v50.z), 24.0));
        V3Neg(&v60, &self->vel);
        V3Normalize(&v60, &v70);
        V3Mul(&v80, &v60, (f32)(D_003F736C % 24) * 0.5f);
        V3Add(&v70, &v50, &v80);
        v50 = v70;
        face_sprite_add(&v50, -10.0f, 6000.0f, 0, 255, 128, 255, D_003FAC0C, 0, 0);
    }

    {
        Shot *found;

        if (self->homing == 0 && D_003F736C - self->lostAt > 5)
            found = FUN_001f4df0(self, VCALL(Vec3 *, self, 1), &self->vel, 360.0f, 360.0f, 0);
        else
            found = FUN_001f4df0(self, VCALL(Vec3 *, self, 1), &self->vel, 180.0f, 180.0f, 1);

        if (Empty(&self->lock) && self->homing == 0) {
            if (self->locks > self->maxLocks) {
                debug_print(0x800000, D_003DC950, D_003F736C, self->locks);
                self->homing = 1;
            } else if (found) {
                debug_print(0x800000, D_003DC9B0, D_003F736C, found, found->f2C);
                handle_set(&self->lock, found);
                self->locks++;
            }
        }
    }

    if (Valid(&self->lock) && (actor_get_flags(handle_target(&self->lock)) & 0x800000)) {
        handle_set(&self->lock, 0);
        self->fB4 = 0;
        self->lostAt = D_003F736C;
    } else {
        v50 = aim;
        if (Empty(&self->lock) && self->homing != 0) {
            if (Sqrt(V3Dot(&v20, &v20)) > 180.0f) {
                v60 = *VCALL(Vec3 *, hero, 1);
                V3Set(&v70, v20.y, -v20.x, 0.0f);
                V3Normalize(&v70, &v90);
                V3Mul(&v90, &v70, 84.0f);
                V3AddTo(&v60, &v90);
                V3Sub(&v90, &v60, VCALL(Vec3 *, self, 1));
                v50 = v90;
                if (FUN_001f48d8()) face_sprite_add(&v60, 10.0f, 12000.0f, 255, 0, 0, 255, D_003FAC28, 0, 0);
            } else {
                f32 len = Sqrt(V3Dot(&v20, &v20));
                f32 speed;

                self->vel = v20;
                V3Normalize(&self->vel, &v60);
                speed = len / 600.0f * 120.0f;
                if (speed > 120.0f) speed = 120.0f;
                if (speed < 3.0f) speed = 3.0f;
                V3Mul(&v60, &self->vel, speed);
                self->vel = v60;
                if (FUN_001f48d8()) {
                    v60 = *VCALL(Vec3 *, hero, 1);
                    face_sprite_add(&v60, 10.0f, 12000.0f, 255, 2, 255, 255, D_003FAC28, 0, 0);
                }
            }
        } else if (Empty(&self->lock)) {
            v50.x = FUN_00142c98(self->angle);
            v50.y = FUN_00142d50(self->angle);
            v50.z = 0.0f;
        }
        V3Normalize(&v50, &v60);
        V3Scale(&self->vel, lib_powf(0.85f, 1.0f));
        v70 = v50;
        V3Mul(&v60, &v70, 2.0f);
        V3AddTo(&self->vel, &v60);
    }

    {
        VEntry *e = &self->vt[4];
        char *o = (char *)self + e->delta;

        ((void (*)(void *, s16))e->fn)(o, VCALL(s32, self, 3) + 0x1194);
    }
    V3Mul(&v50, &self->vel, 60.0f);
    {
        s32 r = FUN_0027b320(self, &v50, 0, 0);

        if (r & 3) {
            self->hit = 1;
            if (r & 1) {
                if (++self->stuck > 20) {
                    ((void (*)(void *, Vec3 *))self->vt[2].fn)((char *)self + self->vt[2].delta, &v10);
                    self->age = 180;
                }
                goto sparks;
            }
        }
        self->stuck = 0;
    }
sparks:
    if (FUN_00188c88(self) < 0.75f) {
        n = FUN_00188c60(self) & 3;
        for (i = 0; i < n; i++) {
            Vec3 *p;

            v60 = FUN_00188d68(self);
            {
                f32 k = FUN_00188c88(self) * 20.0f;
                V3Set(&v50, v60.x * k, v60.y * k, 0.0f);
            }
            p = VCALL(Vec3 *, self, 1);
            vA0 = FUN_00188d68(self);
            V3Mul(&v70, &vA0, FUN_00188c88(self) * 24.0f);
            V3Add(&v60, p, &v70);
            particle_add(D_006C5590, &v60, &v50, 0.0f);
        }
    }
    if (self->hit) {
        n = (FUN_00188c60(self) & 1) + 1;
        for (i = 0; i < n; i++) {
            Vec3 *p;

            v60 = FUN_00188d68(self);
            V3Mul(&v50, &v60, FUN_00188c88(self) * 40.0f);
            p = VCALL(Vec3 *, self, 1);
            v80 = FUN_00188d68(self);
            V3Mul(&v70, &v80, FUN_00188c88(self) * 12.0f);
            V3Add(&v60, p, &v70);
            particle_add(D_006C5538, &v60, &v50, 0.0f);
        }
        self->hit = 0;
    }
}
