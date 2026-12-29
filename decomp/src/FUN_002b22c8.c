/* FUN_002b22c8: atualização por quadro de um jato preso a um objeto: toca o som, solta partículas para trás dos dois
 * bocais e, a cada 6 quadros, fere os jogadores que estão na linha do jato. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;

typedef struct Obj {
    VEnt *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    u8 p6[0x92];
    s32 on;                 /* 0x098 */
    s32 sndId;              /* 0x09C */
    void *snd;              /* 0x0A0 */
    u8 pA4[0x6E0];
    s32 mode;               /* 0x784 (só no jogador) */
} Obj;

typedef struct Player {
    s32 kind;               /* 0x00 */
    u8 p4[0x68];
    Obj *obj;               /* 0x6C */
    Any *guard;             /* 0x70 */
    u8 p74[0x44];
} Player;                   /* 0xB8 */

extern Player D_006C2D60[];
extern char D_003E5A48[], D_003E5AA8[];
extern char D_006CB3B0[], D_006CB408[], D_006CB460[];
extern u32 D_003F7278;
extern s32 D_003F736C;

extern s32 FUN_00181f50(void *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a36b8(s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001894d0(V3 *, void *, s32);
extern s32 lib_fixunssfsi(f32); /* float para inteiro sem sinal (libgcc) */
extern void particle_add(char *, V3 *, V3 *, f32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s32 effect_on_fire_add(void *, s32, void *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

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

static inline void v3_norm(V3 *v) { v3_mul(v, rsqrt_(v3_dot(v, v))); }

/* direção aleatória unitária; devolve o próprio vetor, como um método que devolve *this */
static inline V3 *rand_dir(V3 *v) {
    v3_set(v, frnd() * 2.0f - 1.0f, frnd() * 2.0f - 1.0f, frnd() * 2.0f - 1.0f);
    {
        V3 *w = v;
        v3_norm(w);
        return w;
    }
}

static inline V3 *get_pos(void *o) {
    VEnt *e = &((Any *)o)->vt[1];
    return (V3 *)e->fn((char *)o + e->delta);
}

/* parte do objeto (entrada 41 da vtable) */
static inline void *get_part(void *o) {
    VEnt *e = &((Any *)o)->vt[41];
    return e->fn((char *)o + e->delta);
}

static inline f32 get_max(void *o) {
    VEnt *e = &((Any *)o)->vt[9];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 guard_on(Any *o) {
    VEnt *e = &o->vt[15];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void guard_hit(Any *o, V3 *p, f32 k) {
    VEnt *e = &o->vt[13];
    ((void (*)(void *, V3 *, f32))e->fn)((char *)o + e->delta, p, k);
}

/* vagas de 16 bytes da pilha */
typedef union V4 { V3 v; f32 pad[4]; } V4;
#define S(off) (s[(off) >> 4].v)

void CaveFireTrap_v23(Obj *self) {
    V4 s[10];
    s32 ok = FUN_00181f50(self, 600);

    if (!self->on) return;
    if (!ok) return;

    if (!self->snd) {
        self->snd = lump_get_entry(D_003E5A48, D_003E5AA8, 1);
        if (self->snd) {
            S(0x00) = *get_pos(self);
            FUN_001a36b8(self->sndId = FUN_001a4640(self->snd, &S(0x00), 1.0f));
        }
    }
    {
        f32 c = FUN_00142d50(self->yaw);

        v3_set(&S(0x00), c, -FUN_00142c98(self->yaw), 0.0f);
    }
    {
        s32 j;

        for (j = 0; j < 2; j++) {
            s32 i, k;

            FUN_001894d0(&S(0x10), self, j);
            for (i = 0; i < 15; i++) {
                S(0x40) = S(0x00);
                v3_scale(&S(0x30), &S(0x40), -3.0f);
                S(0x60) = *rand_dir(&S(0x70));
                v3_scale(&S(0x50), &S(0x60), 0.75f);
                v3_add(&S(0x20), &S(0x30), &S(0x50));
                v3_norm(&S(0x20));
                S(0x30) = S(0x20);
                v3_mul(&S(0x20), 80.0f);
                particle_add(D_006CB3B0, &S(0x10), &S(0x20), 0.0f);

                S(0x50) = S(0x00);
                v3_scale(&S(0x40), &S(0x50), -3.0f);
                S(0x80) = *rand_dir(&S(0x90));
                v3_scale(&S(0x60), &S(0x80), 0.6f);
                v3_add(&S(0x30), &S(0x40), &S(0x60));
                S(0x20) = S(0x30);
                v3_norm(&S(0x20));
                S(0x30) = S(0x20);
                v3_mul(&S(0x20), 80.0f);
                particle_add(D_006CB408, &S(0x10), &S(0x20), 0.0f);
            }
            for (k = 0; k < 10; k++) {
                S(0x40) = S(0x00);
                v3_scale(&S(0x30), &S(0x40), 24.0f);
                v3_add(&S(0x20), &S(0x10), &S(0x30));
                v3_sub(&S(0x50), &S(0x10), &S(0x20));
                v3_scale(&S(0x40), &S(0x50), 0.5f);
                S(0x60) = *rand_dir(&S(0x70));
                v3_add(&S(0x30), &S(0x40), &S(0x60));
                particle_add(D_006CB460, &S(0x20), &S(0x30), 0.0f);
            }
        }
    }
    {
        s32 every = 6;
        s32 i;
        f32 len;

        if (D_003F736C % every) return;
        len = 200.0f;
        v3_set(&S(0x10), -S(0x00).x, -S(0x00).y, -S(0x00).z);
        S(0x00) = S(0x10);
        for (i = 0; i < 2; i++) {
            V3 *a = get_pos(D_006C2D60[i].obj);
            V3 *b = get_pos(self);
            f32 d;

            v3_set(&S(0x10), a->x - b->x, a->y - b->y, 0.0f);
            d = v3_dot(&S(0x10), &S(0x00));
            if (d >= -len && d <= len) {
                Any **g = &D_006C2D60[i].guard;
                f32 dist;

                S(0x30) = S(0x00);
                v3_scale(&S(0x20), &S(0x30), d);
                v3_sub(&S(0x30), &S(0x10), &S(0x20));
                dist = S(0x30).x * S(0x30).x + S(0x30).y * S(0x30).y;
                if (*g && guard_on(*g) && dist < 5184.0f) {
                    guard_hit(*g, &S(0x30), 0.5f);
                } else if (dist < 1296.0f) {
                    if (D_006C2D60[i].kind == 1) {
                        s32 mode = D_006C2D60[i].obj->mode;
                        u32 flags;
                        
                        f32 lo;

                        flags = (mode == 0 || mode == 2) ? 0x8000010 : 0x40000010;
                        
                        lo = get_max(get_part(D_006C2D60[i].obj)) * 0.5f;
                        FUN_00163408(lo, get_max(get_part(D_006C2D60[i].obj)) * 0.5f, D_006C2D60[i].obj, self, flags, 0, 0, 0, 0);
                        effect_on_fire_add(D_006C2D60[i].obj, 60, self);
                    } else {
                        FUN_00163408(5.0f, 5.0f, D_006C2D60[i].obj, self, 0x10, 0, 0, 0, 0);
                    }
                }
            }
        }
    }
}
