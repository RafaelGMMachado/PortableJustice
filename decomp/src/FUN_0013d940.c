/* FUN_0013d940: EffectRoundConsoleScreen, desenho por quadro: liga os 8 pontos da borda com partículas. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;
typedef struct Obj Obj;
typedef struct Handle {
    Obj *p;
} Handle;
/* EffectRoundConsoleScreen: partículas em volta da tela redonda de um console. */
typedef struct Screen {
    s32 f0;
    Handle target; /* 0x04 */
    void *vt;      /* 0x08 */
    s32 kind;      /* 0x0C: emissor usado (0 a 3) */
} Screen;

extern s32 D_003F786C;
extern struct { u32 v; } D_003F7278;
extern char D_004D5680[], D_004D56D8[], D_004D5730[], D_004D5788[], D_004D57E0[];

extern void particle_add(void *em, V3 *pos, V3 *vel, f32 age);
extern Obj *handle_target(Handle *h);
extern void FUN_00259790(Obj *o, u32 i, V3 *pos, V3 *dir);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_acc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

static inline s32 rnd_n(u32 n)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return (D_003F7278.v >> 16) % n;
}

void EffectRoundConsoleScreen_v1(Screen *self)
{
    char *em;
    s32 i;

    if (D_003F786C) {
        return;
    }
    em = D_004D5680;
    if (self->kind == 0) {
        em = D_004D56D8;
    } else if (self->kind == 1) {
        em = D_004D5730;
    } else if (self->kind == 2) {
        em = D_004D5788;
    } else if (self->kind == 3) {
        em = D_004D57E0;
    }
    for (i = 0; i < 8; i++) {
        V3 opp, pos, vel, dir, next;
        V3 v50, v60, v70;
        s32 j;

        v3_set(&opp, 0.0f, 0.0f, 0.0f);
        v3_set(&pos, 0.0f, 0.0f, 0.0f);
        v3_set(&vel, 0.0f, 0.0f, 0.0f);
        v3_set(&dir, 0.0f, 0.0f, 0.0f);
        v3_set(&next, 0.0f, 0.0f, 0.0f);
        FUN_00259790(handle_target(&self->target), i, &pos, &vel);
        FUN_00259790(handle_target(&self->target), (i + 4) % 8, &opp, &dir);
        FUN_00259790(handle_target(&self->target), (i + 1) % 8, &next, &dir);
        v3_sub(&v70, &pos, &opp);
        v3_scale(&vel, 6.0f);
        v3_mul(&v60, &v70, 0.048f);
        v3_add(&v50, &vel, &v60);
        vel = v50;
        particle_add(em, &pos, &vel, 0.0f);
        v3_sub(&v60, &next, &pos);
        v3_mul(&v50, &v60, 0.2f);
        v60 = pos;
        for (j = 0; j < 5; j++) {
            v3_acc(&v60, &v50);
            particle_add(em, &v60, &vel, 0.0f);
            if (rnd_n(100) < 20) {
                particle_add(em, &v60, &vel, 0.0f);
            }
        }
    }
}
