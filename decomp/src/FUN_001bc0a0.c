/* Ponto 600 unidades à frente da câmera (terceira coluna da matriz de visão). Nomes são hipóteses. */
typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat43 { f32 m[4][3]; } Mat43;

extern Mat43 D_006BC800;
extern V3 D_006BC8F0;
extern V3 D_006BC900;

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

void FUN_001bc0a0(void)
{
    V3 out;
    V3 sc;
    V3 dir;

    v3_set(&dir, D_006BC800.m[0][2], D_006BC800.m[1][2], D_006BC800.m[2][2]);
    v3_mul(&sc, &dir, 600.0f);
    v3_add(&out, &D_006BC8F0, &sc);
    D_006BC900 = out;
}
