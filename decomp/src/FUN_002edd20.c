#include "../include/function_names.h"
#include "../include/common.h"

__asm__(".extern D_003F9C04, 4");
__asm__(".extern D_003F9BD4, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef union V4 { V3 v; f32 pad[4]; } V4; /* vaga de 16 bytes da pilha (C34) */
typedef union Fr { /* vagas de 16 bytes; no bloco dos jogadores, dois vetores de 3 */
    V4 s[11];
    struct { V3 aim; f32 g0; V3 va[3]; f32 gap[7]; V3 vb[3]; } c;
} Fr;
#define S(off) (fr.s[(off) >> 4].v)
typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;

typedef struct Part { VEnt *vt; u8 pad4[8]; VEnt *vtC; } Part;

typedef struct Obj {
    VEnt *vt;                               /* 0x000 */
    u8 pad4[0x58 - 4];
    s32 f58;                                /* 0x058 */
    u8 pad5C[0x168 - 0x5C];
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x48C - 0x174];
    s32 f48C;
    u8 pad490[0x498 - 0x490];
    V3 pos;                                 /* 0x498 */
    u8 pad4A4[0x4CC - 0x4A4];
    s32 f4CC;
    s32 pad4D0;
    s32 f4D4;
    s32 pad4D8;
    s32 f4DC;
    u8 pad4E0[0x4F0 - 0x4E0];
    struct Obj *f4F0;
    s32 pad4F4;
    s32 f4F8;
    s32 pad4FC;
    s32 f500;
    s32 pad504;
    s32 f508;
    u8 pad50C[0x768 - 0x50C];
    Part *f768;
    s32 pad76C;
    Part *f770;
    u8 pad774[0x784 - 0x774];
    s32 f784;
    s32 pad788;
    s32 f78C;
} Obj;

typedef struct Player { u8 pad0[0x6C]; Obj *obj; u8 pad70[0xB8 - 0x70]; } Player;

extern Player D_006C2D60[];
extern char D_003E8790[], D_003E87D0[], D_003E8950[], D_003E8960[];
extern char D_003F9C08[];
extern VEnt D_003C2B30[];
extern char D_006CC9C0[], D_006CCA18[];
extern u32 D_003F7278;
extern s32 D_003F7EA8;
extern s32 D_003F8064;
extern char *D_003F9BD4;
extern s32 D_003F9C04;


extern s32 D_003FABF8;

extern float sqrtf(float);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a43f8(void *, Obj *, f32);
extern s32 lib_fixunssfsi(f32 v); /* float para inteiro sem sinal (libgcc) */
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_0015ead0(s32, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00128150(Obj *, s32, V3 *, s32, s32, s32);
extern void FUN_00163408(f32, f32, Obj *, s32, s32, s32, s32, s32, s32);
extern void FUN_0010dbe0(s32, V3 *, s32, f32, f32);
extern Obj *FUN_0017b380(s32);
extern void GameObject_construct_00188550(Obj *, char *, V3 *, s32);
extern void StandardModel_construct_002bf378(void *);
extern void FUN_00258288(Obj *);
extern void FUN_00187bd8(Obj *, void *);
#ifdef __mips__
extern void floor_sprite_add_rotated(V3 *, f32, s32, s32, s32, s32);
#else
extern void floor_sprite_add_rotated(V3 *, s32, s32, s32, s32, f32);
#endif
extern void *FUN_00296300(void);
extern void dirty_ParticleEffect_construct(Obj *, V3 *, s32);
extern s32 effect_on_fire_add(Obj *, s32, void *);
extern void FUN_0011ba58(Obj *, s32);
extern void FUN_002eb8c0(Obj *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_mad(V3 *r, V3 *s, V3 *a, V3 *b, f32 k) {
    v3_scale(s, b, k);
    v3_add(r, a, s);
}


static inline V3 *get_pos(Obj *o) {
    VEnt *e = &o->vt[1];
    return (V3 *)e->fn((char *)o + e->delta);
}

static inline void set_pos(Obj *o, V3 *p) {
    VEnt *e = &o->vt[2];
    e->fn((char *)o + e->delta, p);
}

static inline f32 dist2d(V3 *a, V3 *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    return sqrtf(dx * dx + dy * dy);
}

static inline f32 frnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * (1.0f / 65536.0f);
}

static inline f32 rsqrt_(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}

static inline void v3_norm(V3 *v) {
    f32 k = rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= k;
    v->y *= k;
    v->z *= k;
}


/* direcao aleatoria unitaria; devolve o proprio vetor, como um metodo que devolve *this */
static inline V3 *rand_dir(V3 *v) {
    v3_set(v, frnd() * 2.0f - 1.0f, frnd() * 2.0f - 1.0f, frnd() * 2.0f - 1.0f);
    {
        V3 *w = v;
        v3_norm(w);
        return w;
    }
}

/* parte do objeto (entrada 39 da vtable) */
static inline Obj *get_comp(Obj *o) {
    VEnt *e = &o->vt[39];
    return (Obj *)e->fn((char *)o + e->delta);
}

/* entrada `slot` da parte, com o recurso carregado; bloco simples: `do { } while (0)` muda a ordem das instrucoes */
#define VCALL_NAME(o, slot, name) {                                  \
        Obj *s_ = get_comp(o);                                       \
        VEnt *f_ = &s_->vt[slot];                                    \
        char *self_ = (char *)s_ + f_->delta;                        \
        f_->fn(self_, FUN_00176f38(D_003E87D0, name, 1));            \
    }

static inline Obj *spawn(V3 *p, V3 *t) {
    Obj *o = FUN_0017b380(0x88);
    *t = *p;
    GameObject_construct_00188550(o, D_003F9C08, t, 0);
    o->vt = D_003C2B30;
    StandardModel_construct_002bf378(&o->f58);
    FUN_00258288(o);
    VCALL_NAME(o, 3, D_003E8950)
    VCALL_NAME(o, 5, D_003E8960)
    FUN_00188fd0(o, actor_get_flags(o) | 0x2000);
    return o;
}

static inline void attach(Obj *o) {
    VEnt *e = &o->vt[39];
    Obj *s = (Obj *)e->fn((char *)o + e->delta);
    VEnt *f = &s->vt[2];
    FUN_00187bd8(o, f->fn((char *)s + f->delta));
}

s32 FUN_002edd20(Obj *self, s32 dir) {
    Fr fr;
#define aim S(0x00)
    Obj *list[0x40];
    s64 mask;
    f32 t = (f32)++D_003F9C04 / 75.0f;

    if (D_003F9C04 == 1) {
        FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BD4, 1), self, 1.0f);
    }
    aim.x = 0.0f;
    aim.y = 0.0f;
    aim.z = 0.0f;
    if (self->f4DC != 0) {
        if (dir == 0) {
            v3_set(&S(0x20), 900.0f, 0.0f, 50.0f);
            v3_add(&S(0x10), &self->pos, &S(0x20));
            aim = S(0x10);
        } else if (dir == 1) {
            v3_set(&S(0x30), 0.0f, -900.0f, 50.0f);
            v3_add(&S(0x10), &self->pos, &S(0x30));
            aim = S(0x10);
        } else if (dir == 2) {
            v3_set(&S(0x20), -900.0f, 0.0f, 50.0f);
            v3_add(&S(0x10), &self->pos, &S(0x20));
            aim = S(0x10);
        }
        {
            v3_sub(&S(0x40), get_pos(D_006C2D60[D_003F8064].obj), &aim);
            v3_scale(&S(0x20), &S(0x40), t);
            v3_add(&S(0x10), &aim, &S(0x20));
            aim = S(0x10);
        }
    } else {
        f32 len = t * -920.0f + 900.0f;
        if (dir == 0) {
            v3_set(&S(0x20), len, 0.0f, 50.0f);
            v3_add(&S(0x10), &self->pos, &S(0x20));
            aim = S(0x10);
        } else if (dir == 1) {
            v3_set(&S(0x20), 0.0f, -len, 50.0f);
            v3_add(&S(0x10), &self->pos, &S(0x20));
            aim = S(0x10);
        } else if (dir == 2) {
            v3_set(&S(0x20), -len, 0.0f, 50.0f);
            v3_add(&S(0x10), &self->pos, &S(0x20));
            aim = S(0x10);
        }
    }

    if (D_003F9C04 == 1) {
#define a fr.c.va
#define b fr.c.vb
        V3 *tp;
        s32 i, j, k;
        {
            V3 *p = a;
            for (k = 2; k != -1; k--) { v3_set(p, 0.0f, 0.0f, 0.0f); p++; }
            p = b;
            for (k = 2; k != -1; k--) { v3_set(p, 0.0f, 0.0f, 0.0f); p++; }
        }
        tp = &S(0x80);
        { v3_set(&S(0x90), 900.0f, 0.0f, 0.0f); v3_add(&S(0x80), &self->pos, &S(0x90)); a[0] = S(0x80); }
        { v3_set(&S(0xA0), 0.0f, -900.0f, 0.0f); v3_add(&S(0x80), &self->pos, &S(0xA0)); a[1] = S(0x80); }
        { v3_set(&S(0x90), -900.0f, 0.0f, 0.0f); v3_add(&S(0x80), &self->pos, &S(0x90)); a[2] = S(0x80); }
        v3_set(&S(0x80), -1.0f, 0.0f, 0.0f); b[0] = S(0x80);
        v3_set(&S(0x80), 0.0f, 1.0f, 0.0f); b[1] = S(0x80);
        v3_set(&S(0x80), 1.0f, 0.0f, 0.0f); b[2] = S(0x80);
        for (j = 0; j < 2; j++) {
            if (D_006C2D60[j].obj != 0) {
                for (i = 0; i < 3; i++) {
                    if (dist2d(get_pos(D_006C2D60[j].obj), &a[i]) < 240.0f) {
                        f32 k = 300.0f;
                        if (i == dir) k = 500.0f;
                        v3_mad(&S(0x80), &S(0x90), &a[i], &b[i], k);
                        set_pos(D_006C2D60[j].obj, tp);
                    }
                }
            }
        }
    }

    {
        s32 n;
        V3 *src;
        D_003F7EA8 = 0;
        src = &aim;
        S(0x30) = *rand_dir(&S(0x40));
        v3_scale(&S(0x20), &S(0x30), 20.0f);
        v3_add(&S(0x10), src, &S(0x20));
        for (n = 0; n < 35; n++) {
            S(0x30) = *rand_dir(&S(0x40));
            v3_scale(&S(0x20), &S(0x30), 30.0f);
            D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
            if ((s32)((D_003F7278 >> 16) % 100) < 6) {
                particle_add(D_006CCA18, &S(0x10), &S(0x20), 0.0f);
            }
            particle_add(D_006CC9C0, &S(0x10), &S(0x20), 0.0f);
        }
        D_003F7EA8 = 1;
    }
    FUN_0015ead0(1, 12.0f);

    {
        s32 i = 0;
        Obj *o;

        mask = 0x2400800200;
        FUN_00181bb8(&mask);
        v3_set(&S(0x30), 10000.0f, 10000.0f, 10000.0f);
        v3_sub(&S(0x20), &self->pos, &S(0x30));
        v3_set(&S(0x40), 10000.0f, 10000.0f, 10000.0f);
        v3_add(&S(0x30), &self->pos, &S(0x40));
        FUN_00182890(&S(0x20), &S(0x30), list, 0x40);
        FUN_00181bd0();

        for (; list[i] != 0; i++) {
            o = list[i];
            if (o != self && o != 0 && o != self->f4F0) {
                f32 range;
                v3_set(&S(0x40), 0.0f, 0.0f, 0.0f);
                range = 176.0f;
                if (dir == 0) {
                    if (D_003F9C04 == 1) {
                        v3_set(&S(0x60), 900.0f, 0.0f, 0.0f);
                        v3_add(&S(0x50), &self->pos, &S(0x60));
                        if (dist2d(get_pos(o), &S(0x50)) < range) {
                            VEnt *e = &o->vt[2];
                            char *self_ = (char *)o + e->delta;
                            v3_set(&S(0x70), 600.0f, 0.0f, 0.0f);
                            v3_add(&S(0x60), &self->pos, &S(0x70));
                            e->fn(self_, &S(0x60));
                        }
                    }
                    { v3_set(&S(0x50), -1.0f, 0.0f, 0.0f); S(0x40) = S(0x50); }
                } else if (dir == 1) {
                    if (D_003F9C04 == 1) {
                        v3_set(&S(0x60), 0.0f, -900.0f, 0.0f);
                        v3_add(&S(0x50), &self->pos, &S(0x60));
                        if (dist2d(get_pos(o), &S(0x50)) < range) {
                            VEnt *e = &o->vt[2];
                            char *self_ = (char *)o + e->delta;
                            v3_set(&S(0x70), 0.0f, -600.0f, 0.0f);
                            v3_add(&S(0x60), &self->pos, &S(0x70));
                            e->fn(self_, &S(0x60));
                        }
                    }
                    { v3_set(&S(0x50), 0.0f, 1.0f, 0.0f); S(0x40) = S(0x50); }
                } else if (dir == 2) {
                    if (D_003F9C04 == 1) {
                        v3_set(&S(0x60), -900.0f, 0.0f, 0.0f);
                        v3_add(&S(0x50), &self->pos, &S(0x60));
                        if (dist2d(get_pos(o), &S(0x50)) < range) {
                            VEnt *e = &o->vt[2];
                            char *self_ = (char *)o + e->delta;
                            v3_set(&S(0x70), -600.0f, 0.0f, 0.0f);
                            v3_add(&S(0x60), &self->pos, &S(0x70));
                            e->fn(self_, &S(0x60));
                        }
                    }
                    { v3_set(&S(0x50), 1.0f, 0.0f, 0.0f); S(0x40) = S(0x50); }
                }

                if (dist2d(get_pos(o), &aim) < 64.0f) {
                    v3_scale(&S(0x40), &S(0x40), 500.0f);
                    if (actor_get_flags(o) & 0x100000) {
                        if (o->f784 == 0xF) {
                            Part *c = o->f768;
                            VEnt *e = &c->vtC[5];
                            s32 mode = 3;
                            if (e->fn((char *)c + e->delta, mode) != 0) o->f78C = mode;
                        }
                    }
                    if (D_003F9C04 < 39) {
                        FUN_00128150(o, 5, &S(0x40), 0, 0, 1);
                    } else {
                        FUN_00163408(0.0f, 0.0f, o, 0, 0x40000020, 0, 0, 0, 0);
                    }
                    FUN_00163408(100.0f, 100.0f, o, 0, 0x20, 0, 0, 0, 0);
                } else if (actor_get_flags(o) & 0x1000000000) {
                    if (o != self) {
                        FUN_00163408(10000.0f, 10000.0f, o, 0, 0x20, 0, 0, 0, 0);
                    }
                }
            }
        }
    }

    if (self->f4CC == 1 && D_003F9C04 == 30) {
        s32 j;
        for (j = 0; j < 2; j++) {
            if (D_006C2D60[j].obj != 0 && !(actor_get_flags(D_006C2D60[j].obj) & 0x800000)) {
                Obj *o = D_006C2D60[j].obj;
                if (o->f784 == 0x11) {
                    Part *c = o->f770;
                    VEnt *e = &c->vtC[5];
                    if (e->fn((char *)c + e->delta, 0) != 0) o->f78C = 0;
                }
            }
        }
        {
            S(0x40) = *get_pos(self);
            S(0x40).z += 10.0f;
            FUN_0010dbe0(D_003FABF8, &S(0x40), 0x50, 5.0f, 340.0f);
        }
    }

    if (1.0f <= t) {
        D_003F9C04 = 0;
        v3_set(&S(0x40), 0.0f, 0.0f, 0.0f);
        if (dir == 0) {
            Obj *o;
            v3_set(&S(0x60), 540.0f, 0.0f, 0.5f);
            v3_add(&S(0x50), &self->pos, &S(0x60));
            S(0x40) = S(0x50);
            v3_set(&S(0x60), 700.0f, 0.0f, 0.5f);
            v3_add(&S(0x50), &self->pos, &S(0x60));
            o = spawn(&S(0x50), &S(0x60));
            attach(o);
        } else if (dir == 1) {
            Obj *o;
            v3_set(&S(0x60), 0.0f, -530.0f, 0.5f);
            v3_add(&S(0x50), &self->pos, &S(0x60));
            S(0x40) = S(0x50);
            v3_set(&S(0x60), 0.0f, -680.0f, 0.5f);
            v3_add(&S(0x50), &self->pos, &S(0x60));
            o = spawn(&S(0x50), &S(0x60));
            {
                VEnt *e = &o->vt[4];
                e->fn((char *)o + e->delta, 0x3FFF);
            }
            attach(o);
        } else if (dir == 2) {
            Obj *o;
            v3_set(&S(0x60), -440.0f, 0.0f, 0.5f);
            v3_add(&S(0x50), &self->pos, &S(0x60));
            S(0x40) = S(0x50);
            v3_set(&S(0x60), -555.0f, 0.0f, 0.5f);
            v3_add(&S(0x50), &self->pos, &S(0x60));
            o = spawn(&S(0x50), &S(0x60));
            attach(o);
        }
#ifdef __mips__
        floor_sprite_add_rotated(&S(0x40), 180.0f, 0, 0, 0, 0);
#else
        floor_sprite_add_rotated(&S(0x40), 0, 0, 0, 0, 180.0f);
#endif
#ifdef __mips__
        floor_sprite_add_rotated(&S(0x40), 180.0f, 0, 0, 0, 0);
#else
        floor_sprite_add_rotated(&S(0x40), 0, 0, 0, 0, 180.0f);
#endif
        if (self->f4F8 != 0 && self->f4F0 != 0) {
            if (self->f4D4 != 0) {
                S(0x50) = *get_pos(self->f4F0);
                S(0x50).z += 75.0f;
                FUN_00296300();
                dirty_ParticleEffect_construct(FUN_0017b380(0x68), &S(0x50), 1);
                effect_on_fire_add(self, 0x78, 0);
                self->f4F0->f168 = 0;
                self->f4F0->f170 = 1;
                FUN_00188fd0(self->f4F0, actor_get_flags(self->f4F0) | 0x200);
                self->f4D4 = 0;
                FUN_0011ba58(self->f4F0, 0x32);
                FUN_00188fd0(self, actor_get_flags(self) & ~(((s64)1) << 39));
                if (self->f4CC == 1) {
                    FUN_00163408(999999.0f, 999999.0f, self, 0, 0, 0, 0, 0, 0);
                }
                self->f508 = 1;
                self->f500 = 0;
                if (self->f48C != 0xB) FUN_002eb8c0(self);
            }
        }
        return 0;
    }
    return 1;
}
