/* FUN_00199288: atualiza a corda presa entre o objeto (from->pos) e `target`. Na primeira vez (reset) estica os
 * pontos em linha reta; depois faz quatro passes de FUN_003895e8. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Particle { V3 pos, vel; } Particle;
typedef struct Rope {
    s32 count;              /* 0x00 */
    f32 mass;
    s32 unk8;
    f32 stiffness;
    f32 damping;
    Particle *p;            /* 0x14 */
    char p18[0x54];
    f32 slack;              /* 0x6C */
    s32 reset;              /* 0x70 */
} Rope;
struct Node { char p0[0x24]; V3 pos; };
typedef struct Pass { V3 *target, *other; s32 first, last, step; f32 length; } Pass;
typedef struct Passes { Pass p[4]; } Passes;

extern f32 sqrtf(f32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_003895e8(Rope *, V3 *, V3 *, s32, s32, s32, f32, f32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3_scale(V3 *r, V3 v, f32 s)
{
    v3_set(r, v.x * s, v.y * s, v.z * s);
}
/* elemento de um inicializador de vetor: o cc1 zera o elemento e grava so os campos nao nulos */
#define CLEAR(e) FUN_00374bec(&(e), 0, sizeof(Pass))

void FUN_00199288(Rope *self, struct Node *from, V3 *target, f32 dt)
{
    V3 a, d, pos, off;

    v3_set(&a, from->pos.x, from->pos.y, from->pos.z);
    if (self->reset) {
        s32 i;

        v3_sub(&d, target, &a);
        for (i = 0; i < self->count; i++) {
            v3_scale(&off, d, (f32)i / ((f32)self->count - 1.0f));
            v3_add(&pos, &a, &off);
            self->p[i].pos = pos;
            v3_set(&pos, 0.0f, 0.0f, 0.0f);
            self->p[i].vel = pos;
        }
        self->reset = 0;
    } else {
        Passes run, tmp, init;
        f32 len;
        s32 i, k;

        v3_sub(&d, &a, target);
        len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) * self->slack;
        CLEAR(init.p[0]);
        init.p[0].target = target;
        init.p[0].other = &a;
        init.p[0].first = self->count - 1;
        init.p[0].step = -1;
        init.p[0].length = len;
        CLEAR(init.p[1]);
        init.p[1].target = &a;
        init.p[1].other = target;
        init.p[1].last = self->count - 1;
        init.p[1].step = 1;
        init.p[1].length = len;
        CLEAR(init.p[2]);
        init.p[2].target = target;
        init.p[2].other = &a;
        init.p[2].first = self->count - 1;
        k = self->count / 3 + 1;
        init.p[2].last = self->count - k;
        init.p[2].step = -1;
        init.p[2].length = len * 0.333f;
        CLEAR(init.p[3]);
        init.p[3].target = &a;
        init.p[3].other = target;
        init.p[3].last = self->count / 3;
        init.p[3].step = 1;
        init.p[3].length = len * 0.333f;
        tmp = init;
        run = tmp;
        for (i = 0; i < 4; i++)
            FUN_003895e8(self, run.p[i].target, run.p[i].other, run.p[i].first, run.p[i].last, run.p[i].step, dt,
                         run.p[i].length);
    }
}
