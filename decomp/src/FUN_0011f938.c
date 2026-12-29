/* FUN_0011f938: update de um emissor temporario (-Os -G8). Molde de FUN_00120580, que nao tem o contador
 * em +0x0C e usa a extensao em +0x0C (aqui +0x14) e o objeto de +0x48 (aqui +0x50).
 * Decrementa o contador; ao zerar (ou com o bit 0x800000 do ator) se apaga (vtable em +0x08, entrada 0xA8).
 * Senao, em 30% das vezes pega a posicao do ator, soma um deslocamento aleatorio e emite uma de duas
 * particulas.
 * O que fez casar:
 *  - temporarios do C++ como locais no nivel da funcao (t1..t4), reaproveitados nos dois ramos: variaveis
 *    de bloco ganham slot proprio e o quadro fica 32 bytes maior;
 *  - randvec com ponteiro de saida (vetor direto no slot) e a copia "tN = tM" em seguida;
 *  - if / else if no sorteio final (switch inverte o primeiro desvio). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };
typedef struct H { void *p; } H;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFVI)(void *, s32);

struct Self {
    s32 x0;         /* 0x00 */
    H h;            /* 0x04 */
    char *vt;       /* 0x08 */
    s32 count;      /* 0x0C */
    s32 x10;        /* 0x10 */
    V3 ext;         /* 0x14 */
    char p20[0x30];
    void *x50;      /* 0x50 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })

extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
extern s32 anim_advance(void *, f32, V3 *, void *, s32);
extern void particle_add(void *, V3 *, V3 *, f32);

extern u32 D_003F7278;
extern char D_004D4448[];
extern char D_004D44A0[];
extern V3 D_004D5838;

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

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void v3scale(V3 *out, V3 *v, f32 k)
{
    v3set(out, v->x * k, v->y * k, v->z * k);
}

static inline void v3sum(V3 *out, V3 *a, V3 *b)
{
    v3set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3add(V3 *v, V3 *w)
{
    v->x += w->x;
    v->y += w->y;
    v->z += w->z;
}

s32 EffectStunned_v2(struct Self *self)
{
    V3 pos;
    V3 sum;
    V3 t1, t2, t3, t4;

    if (--self->count <= 0 || (actor_get_flags(handle_target(&self->h)) & 0x800000)) {
        if (self) {
            struct VE *e = (struct VE *)(self->vt + 0xA8);
            ((PFVI)e->f)((char *)self + e->d, 3);
        }
        return 0;
    }
    anim_advance(&self->x50, 1.0f, 0, 0, 0);
    if (rnd() % 100 < 30) {
        pos = *(V3 *)VCALL(PFP, handle_target(&self->h), 0x8);
        if (VCALL(PFI, VCALL(PFP, handle_target(&self->h), 0x130), 0x50)) {
            v3scale(&t1, &self->ext, 0.5f);
            randvec(&t4);
            t3 = t4;
            v3scale(&t2, &t3, 15.0f);
            v3sum(&sum, &t1, &t2);
            v3add(&pos, &sum);
        } else {
            randvec(&t3);
            t2 = t3;
            v3scale(&t1, &t2, 15.0f);
            v3sum(&sum, &self->ext, &t1);
            v3add(&pos, &sum);
        }
        {
            u32 k = rnd() & 1;

            if (k == 0) {
                particle_add(D_004D4448, &pos, &D_004D5838, 0.0f);
            } else if (k == 1) {
                particle_add(D_004D44A0, &pos, &D_004D5838, 0.0f);
            }
        }
    }
    return 1;
}
