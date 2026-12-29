/* Desenha, em cada ponto ativo do modelo, um halo de tamanho pulsante e um brilho deslocado numa
 * direcao aleatoria. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mat34;

extern u32 D_003F7278;
asm(".extern D_003F8068, 4");
extern f32 D_003F8068;
extern s32 D_003FAC20;

extern s32 FUN_00180d48(void *);
#ifdef __mips__
extern s32 FUN_0017d9b0(void *, s32);
extern void FUN_00180e30(void *, s32);
#else  /* a máscara tem 64 bits */
extern long long FUN_0017d9b0(void *, s32);
extern void FUN_00180e30(void *, long long);
#endif
extern s32 FUN_00180e10(void *, s32);
extern void FUN_00181338(void *o, Mat34 *m, s32 frame, V3 *out, f32 scale, f32 *outY);
extern f32 FUN_00142d50(s32);
/* No EE a posicao dos floats no prototipo nao muda os registradores, so' a ordem das cargas. */
extern void face_sprite_add(V3 *p, f32 h, f32 i, s32 a, s32 b, s32 c, s32 d, s32 e, s16 f, s32 g);
#define SPRITE(h, i, p, a, b, c, d, e, f, g) FUN_0018c218(p, h, i, a, b, c, d, e, f, g)
extern void face_sprites_draw(s32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* sorteia um vetor na esfera unitaria */
static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void jitter(V3 *out, V3 *base)
{
    V3 off;
    V3 t;

    randvec(&t);
    off = t;
    v3sum(out, base, &off);
}

void FUN_001a6818(void *model, u32 color, Mat34 *m, f32 scale)
{
    s32 count;
    s32 i;

    count = FUN_00180d48(model);
    FUN_00180e30(model, FUN_0017d9b0(model, 0));
    for (i = 0; i < count; i++) {
        if (FUN_00180e10(model, i)) {
            V3 pos;
            f32 size;

            v3set(&pos, 0.0f, 0.0f, 0.0f);
            FUN_00181338(model, m, i, &pos, scale, &size);
            size /= scale + scale;
            {
                s32 step;
                s32 tex;
                f32 base;
                f32 big;
                V3 p;
                V3 *pp;

                D_003F8068 += 0.5f;
                step = D_003F8068 + 0.499f;
                tex = D_003FAC20;
                big = size + 10000.0f;
                base = size * 0.01f;
                base += 5000.0f;
                SPRITE(1.0f, big + FUN_00142d50(step << 6) * 250.0f, &pos,
                             color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF,
                             (color >> 24) + 7, tex, step << 6, 3);
                jitter(&p, &pos);
                /* Sem codigo: impede o gcse de igualar os deslocamentos de step das duas chamadas. */
                asm("" : "=r"(step) : "0"(step));
                pp = &p;
                SPRITE(1.0f, base + FUN_00142d50(step << 6) * 10.0f, pp,
                             0xFF, 0xFF, 0xFF, 0xF, tex, step << 6, 3);
            }
        }
    }
    face_sprites_draw(2);
}
