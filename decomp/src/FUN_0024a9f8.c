/* FUN_0024a9f8: nascimento de particulas do "Coldbreath" (nome na string de debug). Irma da FUN_0024a9f8. */
#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    char pad00[0x4];
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    char pad0C[0x30];
    V3 pos;             /* 0x3C */
    V3 dirA;            /* 0x48 */
    V3 dirB;            /* 0x54 */
    V3 dirC;            /* 0x60 */
    V3 spread;          /* 0x6C */
    f32 rate;           /* 0x78 */
    f32 length;         /* 0x7C */
} Emitter;

extern s32 D_003F7F60;
extern u32 D_003F7278;

extern s32 D_003F736C;
extern char D_003E0818[];

double lib_fptodp(f32);
void debug_print(s32, char *, s32, double, s32);
void FUN_0024a3c0(Emitter *, V3 *, V3 *);
void FUN_0024a870(Emitter *, V3 *, V3 *);

static inline void v3_set(V3 *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void v3_scale(V3 *out, V3 *a, f32 s) {
    v3_set(out, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *out, V3 *a, V3 *b) {
    v3_set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_inc(V3 *a, V3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

/* nivel de detalhe global (1..5) tem prioridade sobre o do emissor */
static inline s32 quality(s32 level) {
    s32 r = level;
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5) {
        r = D_003F7F60;
    }
    return r;
}

static inline s32 game_rand(s32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (s32)(D_003F7278 >> 16) % n;
}

static inline f32 frand(Emitter *self) {
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

void FUN_0024a9f8(Emitter *self) {
    V3 vel;
    V3 pos;
    /* temporarios do C++: os nomes sao o deslocamento na pilha; o reuso e do original */
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    s32 count;
    s32 n;
    s32 total;
    s32 i;
    s32 j;
    s32 range; /* em variavel: o original carrega o 40 ja no prologo */
    f32 k;

    v3_set(&vel, 0.0f, 0.0f, 0.0f);
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    range = 40;
    n = quality(self->level);
    count = 4;
    for (i = 0; i < n; i++) {
        count <<= 1;
    }
    count += 0x19;
    total = count + game_rand(range);
    k = self->rate * 30.0f;
    FUN_0024a3c0(self, &pos, &vel);
    if (self->rate < 1.0f) {
        if (frand(self) < 0.3f) {
            v3_scale(&t30, &self->dirB, self->length);
            v3_add(&t20, &self->pos, &t30);
            pos = t20;
            v3_scale(&t50, &self->spread, 0.5f - frand(self));
            v3_scale(&t40, &t50, 2.0f);
            v3_scale(&t20, &t40, k);
            v3_inc(&pos, &t20);
            FUN_0024a870(self, &pos, &vel);
            v3_scale(&t30, &self->dirA, self->length);
            v3_add(&t20, &self->pos, &t30);
            pos = t20;
            v3_scale(&t40, &self->spread, 0.5f - frand(self));
            v3_scale(&t30, &t40, 2.0f);
            v3_scale(&t20, &t30, k);
            v3_inc(&pos, &t20);
            FUN_0024a870(self, &pos, &vel);
            v3_scale(&t30, &self->dirC, self->length);
            v3_add(&t20, &self->pos, &t30);
            pos = t20;
            v3_scale(&t40, &self->spread, 0.5f - frand(self));
            v3_scale(&t30, &t40, 2.0f);
            v3_scale(&t20, &t30, k);
            v3_inc(&pos, &t20);
            FUN_0024a870(self, &pos, &vel);
        }
    }
    if (!(self->rate <= 0.6f)) {
        s32 born; /* variavel propria: atravessa as chamadas do log */

        born = total + (s32)(frand(self) * (self->rate * 40.0f));
        debug_print(0x800000, D_003E0818, born, lib_fptodp(self->rate), D_003F736C);
        for (j = 0; j < born; j++) {
            FUN_0024a3c0(self, &pos, &vel);
            FUN_0024a870(self, &pos, &vel);
        }
    }
}
