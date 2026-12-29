#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Rng { u32 seed; };

extern struct Rng D_003F7278;
extern char D_005729E0[];

extern s32 FUN_00180d48(void *modelo);
extern void FUN_00180f88(void *modelo, void *no, V3 *pos, s16 tipo, s32 indice, V3 *saida, V3 *normal, s32 f,
                         f32 escala);
extern char *FUN_00158368(V3 *pos);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline u32 proximo(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 randf(void)
{
    return (f32)(s32)proximo() * 0.0000152587890625f;
}

/* Ponto aleatorio dentro da esfera unitaria (sorteia no cubo e rejeita). */
static inline void na_esfera(V3 *out)
{
    V3 r;

    v3_set(&r, 0.0f, 0.0f, 0.0f);
    do {
        f32 x = randf() * 2.0f - 1.0f;
        f32 y = randf() * 2.0f - 1.0f;
        f32 z = randf() * 2.0f - 1.0f;

        v3_set(&r, x, y, z);
    } while (r.x * r.x + r.y * r.y + r.z * r.z > 1.0f);
    *out = r;
}

static inline void esfera2(V3 *out, V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        f32 x = randf() * 2.0f - 1.0f;
        f32 y = randf() * 2.0f - 1.0f;
        f32 z = randf() * 2.0f - 1.0f;

        v3_set(r, x, y, z);
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    *out = *r;
}
static inline V3 esfera_v(void)
{
    V3 r;

    na_esfera(&r);
    return r;
}

static inline void v3_scale(V3 *o, const V3 *a, f32 s)
{
    v3_set(o, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *o, const V3 *a, const V3 *b)
{
    v3_set(o, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline V3 v3_mk(f32 x, f32 y, f32 z)
{
    V3 r;

    v3_set(&r, x, y, z);
    return r;
}

static inline V3 v3_copia(const V3 *a)
{
    return *a;
}

static inline void v3_grava(V3 *o, V3 v)
{
    *o = v;
}

static inline void emite(void *mo, void *no, V3 o, V3 *t, s16 tipo, s32 k, V3 *p, V3 *n) { *t = o; FUN_00180f88(mo, no, t, tipo, k, p, n, 0, 1.0f); }
static inline void emite2(void *mo, void *no, const V3 *o, V3 *t, s16 tipo, s32 k, V3 *p, V3 *n) { *t = *o; FUN_00180f88(mo, no, t, tipo, k, p, n, 0, 1.0f); }
static inline void emite3(void *mo, void *no, const V3 *o, V3 *t, s16 tipo, s32 m, V3 *p, V3 *n) { s32 k = (s32)proximo() % m; *t = *o; FUN_00180f88(mo, no, t, tipo, k, p, n, 0, 1.0f); }
/* Solta n particulas em vertices sorteados de um modelo, todas com velocidade
 * "forca" na direcao dir (ou numa direcao aleatoria se dir for nulo). */
void FUN_00164ea8(const V3 *origem, s16 tipo, void *modelo, void *no, s32 n, char *quem, const V3 *dir,
                  const V3 *desvio, f32 forca)
{
    s32 total = FUN_00180d48(modelo);

    if (total) {
        V3 pos;
        V3 vel;
        s32 i;
        V3 t;

        v3_set(&pos, 0.0f, 0.0f, 0.0f);
        v3_set(&vel, 0.0f, 0.0f, 0.0f);
        i = n; if (i > 0) do {
            f32 x, y, z;
            V3 d;
            V3 r;
            V3 normal;

            if (dir) {
                x = dir->x;
                y = dir->y;
                z = dir->z;
            } else {
                esfera2(&d, &r);
                x = d.x;
                y = d.y;
                z = d.z;
            }
            v3_set(&t, x * forca, y * forca, z * forca);
            vel = v3_copia(&t);
            __asm__ volatile("" : : : "memory");
            {
                { u32 q = D_003F7278.seed * 0x19660D; t = *origem; q += 0x3C6EF35F; D_003F7278.seed = q; FUN_00180f88(modelo, no, &t, tipo, (s32)(q >> 16) % total, &pos, &normal, 0, 1.0f); }
            }
            if (desvio) {
                v3_set(&pos, pos.x + desvio->x, pos.y + desvio->y, pos.z + desvio->z);
            }
            if (quem == D_005729E0) {
                particle_add(FUN_00158368(&pos), &pos, &vel, 0.0f);
            } else {
                particle_add(quem, &pos, &vel, 0.0f);
            }
        } while (--i != 0);
    }
}
