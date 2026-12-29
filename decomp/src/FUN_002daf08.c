/* FUN_002daf08: entra no ataque (estado 9): efeitos, ponto medio entre dois ossos e um ponto 60 a frente.
 * Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char p0[4];
    s16 yaw;            /* 0x4 */
    char p6[0x482];
    s32 state;          /* 0x488 */
    char p48C[4];
    s32 f490;           /* 0x490 */
    char p494[0x98];
    s32 f52C;           /* 0x52C */
    s32 f530;           /* 0x530 */
    s32 f534;           /* 0x534 */
    V3 mid;             /* 0x538 */
    V3 ahead;           /* 0x544 */
    char p550[0x444];
    s32 f994;           /* 0x994 */
    s32 f998;           /* 0x998 */
    void *f99C;         /* 0x99C */
    char f9A0[1];       /* 0x9A0 */
} Self;

extern const char D_003E7900[], D_003E7910[], D_003E7920[];

extern void FUN_002cac98(void *);
extern void FUN_002cb4d0(void *);
extern void FUN_002cae10(void *, const char *);
extern void FUN_001a5b60(char *, s32);
extern void FUN_001a5a88(const char *, const char *, void *, f32);
extern void FUN_002caaf0(void *, s32);
extern void FUN_00259670(void *, s32, V3 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_002ca6c8(void *);
extern void FUN_002cc090(void *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void right(V3 *r, Self *o) { f32 s = FUN_00142c98(o->yaw); v3_set(r, s, FUN_00142d50(o->yaw), 0.0f); }

void FUN_002daf08(Self *self) {
    V3 a;
    V3 b;
    V3 h;
    V3 sum;
    V3 off;
    V3 dir;

    self->f490 = 0;
    self->state = 9;
    FUN_002cac98(self);
    FUN_002cb4d0(self);
    FUN_002cae10(self, D_003E7900);
    FUN_001a5b60(self->f9A0, 0);
    FUN_001a5a88(D_003E7910, D_003E7920, self, 1.0f);
    FUN_002caaf0(self, -1);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    FUN_00259670(self, 0x13, &b);
    FUN_00259670(self, 9, &a);
    v3_add(&sum, &b, &a);
    v3_scale(&h, &sum, 0.5f);
    self->f994 = 1;
    self->f534 = 1;
    self->f52C = 0;
    self->f530 = 0;
    self->mid = h;
    right(&dir, self);
    v3_scale(&off, &dir, 60.0f);
    v3_add(&sum, &h, &off);
    self->ahead = sum;
    self->f998 = 0;
    self->f99C = FUN_002ca6c8(self);
    FUN_002cc090(self, 2.5f);
}
