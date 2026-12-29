/* FUN_001583e0: faíscas de um impacto em `pos`: três camadas de partículas com direção `dir`, espalhadas numa esfera de
 * raio `radius`, em quantidade proporcional a `scale`. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern struct { char p0[0x50]; s32 f50; } *D_003FABF8;
extern V3 D_006BC8F0;
extern struct { u32 seed; } D_003F7278;
extern char D_00574350[], D_005742F8[], D_00574248[], D_005741F0[], D_005742A0[], D_00574198[];

extern s32 FUN_00162bf8(V3 *);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }
static inline s32 round_(f32 x)
{
    if (x >= 0.0f)
        return (s32)(x + 0.5f);
    return (s32)(x - 0.5f);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

/* ponto aleatório dentro da esfera de raio 1 */
static inline void sphere(V3 *out, V3 *t)
{
    v3_set(t, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(t, srnd(), srnd(), srnd());
    } while (t->x * t->x + t->y * t->y + t->z * t->z > 1.0f);
    *out = *t;
}
static inline f32 dist2sq(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return dx * dx + dy * dy;
}

/* cada vetor ocupa 16 bytes; os trechos da função dividem as vagas */
typedef struct V3S { V3 v; s32 pad; } V3S;
typedef struct Frame { V3S s[10]; } Frame;
#define S(off) (fr.s[(off) >> 4].v)

void FUN_001583e0(V3 *pos, V3 *dir, f32 radius, f32 scale, s32 back, s32 alt, s32 special)
{
    Frame fr;
    char *em;
    s32 close;
    s32 i, n, k;

    if (!FUN_00162bf8(pos))
        return;
    v3_set(&S(0x00), 0.0f, 0.0f, 0.0f);
    v3_set(&S(0x10), 0.0f, 0.0f, 0.0f);
    v3_set(&S(0x20), 0.0f, 0.0f, 0.0f);
    close = 0;
    if (!D_003FABF8->f50 && dist2sq(pos, &D_006BC8F0) < 209764.0f)
        close = 1;
    n = round_(scale * 3.0f);
    if (back) {
        v3_mul(&S(0x40), dir, 2.0f);
        v3_dif(&S(0x30), pos, &S(0x40));
        S(0x20) = S(0x30);
    } else {
        S(0x20) = *pos;
    }
    if (n > 0) {
        do {
        v3_mul(&S(0x50), dir, 0.75f);
        sphere(&S(0x70), &S(0x80));
        v3_mul(&S(0x60), &S(0x70), 4.0f);
        v3_sum(&S(0x30), &S(0x50), &S(0x60));
        S(0x00) = S(0x30);
        sphere(&S(0x50), &S(0x60));
        v3_mul(&S(0x40), &S(0x50), radius);
        v3_sum(&S(0x30), &S(0x20), &S(0x40));
        S(0x10) = S(0x30);
        if (close)
            particle_add(D_00574350, &S(0x10), &S(0x00), 0.0f);
        else
            particle_add(D_005742F8, &S(0x10), &S(0x00), 0.0f);
        } while (--n != 0);
    }
    if (alt)
        em = D_00574248;
    else
        em = D_005741F0;
    if (special)
        em = D_005742A0;
    n = round_(scale * 10.0f);
    for (i = 0; i < n; i++) {
        v3_mul(&S(0x30), dir, 0.5f);
        S(0x00) = S(0x30);
        sphere(&S(0x50), &S(0x60));
        v3_mul(&S(0x40), &S(0x50), radius);
        v3_sum(&S(0x30), pos, &S(0x40));
        S(0x10) = S(0x30);
        particle_add(em, &S(0x10), &S(0x00), 0.0f);
    }
    for (k = 0; k < 2; k++) {
        v3_mul(&S(0x40), dir, 0.5f);
        sphere(&S(0x60), &S(0x90));
        v3_mul(&S(0x50), &S(0x60), 4.0f);
        v3_sum(&S(0x30), &S(0x40), &S(0x50));
        S(0x00) = S(0x30);
        sphere(&S(0x50), &S(0x60));
        v3_mul(&S(0x40), &S(0x50), radius + 2.0f);
        v3_sum(&S(0x30), pos, &S(0x40));
        S(0x10) = S(0x30);
        particle_add(D_00574198, &S(0x10), &S(0x00), 0.0f);
    }
}
