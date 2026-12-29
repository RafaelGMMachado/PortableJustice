/* FUN_001fb450: SpellColdBreath, sorteia a posicao e a velocidade de uma particula do sopro (molde; irma:
   FUN_001fbc68). */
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

static inline void v3_mul(V3 *a, f32 s) {
    a->x *= s;
    a->y *= s;
    a->z *= s;
}

static inline f32 frand(Emitter *self) {
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

/* ponto sorteado dentro da esfera unitaria, por rejeicao */
static inline void rnd_ball(V3 *r, Emitter *self) {
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        r->x = 2.0f * frand(self) - 1.0f;
        r->y = 2.0f * frand(self) - 1.0f;
        r->z = 2.0f * frand(self) - 1.0f;
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
}

void FUN_001fb450(Emitter *self, V3 *pos, V3 *vel) {
    /* temporarios do C++: os nomes sao o deslocamento na pilha; o reuso e do original */
    V3 t00;
    V3 t10;
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    f32 k;
    f32 side;
    f32 dist;

    *vel = self->dirA;
    if (self->rate > 0.9f) {
        k = self->length * frand(self) * 0.46f;
        if (k < 1.0f)
            k = 1.0f;
        v3_mul(vel, k);
        rnd_ball(&t10, self);
        t00 = t10;
        v3_inc(vel, &t00);
    } else {
        k = frand(self) * 90.0f;
        if (k < 1.0f)
            k = 1.0f;
        v3_mul(vel, k);
    }
    side = frand(self);
    dist = frand(self);
    *pos = self->pos;
    v3_scale(&t30, &self->dirB, side * dist);
    v3_scale(&t20, &t30, self->length);
    v3_scale(&t50, &self->dirC, (1.0f - side) * dist);
    v3_scale(&t40, &t50, self->length);
    v3_add(&t00, &t20, &t40);
    v3_inc(pos, &t00);
    dist *= 30.002998f;
    v3_scale(&t20, &self->spread, 0.5f - frand(self));
    v3_scale(&t10, &t20, 2.0f);
    v3_scale(&t00, &t10, dist);
    v3_inc(pos, &t00);
}
