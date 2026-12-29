/* Construtor derivado de FUN_002c0018 (entidade com 4 pontos V3 em +0x98). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

struct Sub__FUN_002a5f80;

typedef struct Vt__FUN_002a5f80 {
    s16 delta;
    s16 pad;
    void *(*fn)(void *);
} Vt__FUN_002a5f80;

typedef struct Sub__FUN_002a5f80 {
    Vt__FUN_002a5f80 *vt;
} Sub__FUN_002a5f80;

typedef struct Obj__FUN_002a5f80 {
    const void *vt;
    s16 angle;
    char pad06[0x14 - 0x06];
    f32 scale;
    char pad18[0x38 - 0x18];
    V3 pos;
    char pad44[0x58 - 0x44];
    Sub__FUN_002a5f80 sub;
    char pad5C[0x98 - 0x5C];
    V3 point[4];
    s32 fC8;
} Obj__FUN_002a5f80;

extern char D_003C2250[];
extern u8 D_003F9940;
extern u8 D_003F9941;

void ModelEffectActor_construct(Obj__FUN_002a5f80 *, s32, BYREF(V3), s32);
void FUN_00180f88(void *o, void *model, BYREF(V3) pos, s16 angle, s32 frame, V3 *out, f32 *outY, void *mat, f32 scale);
s64 actor_get_flags(Obj__FUN_002a5f80 *);
void FUN_00188fd0(Obj__FUN_002a5f80 *, s64);
void FUN_00181ce8(Obj__FUN_002a5f80 *);

static inline V3 get_pos(Obj__FUN_002a5f80 *o) {
    return o->pos;
}

static inline void *get_model(Sub__FUN_002a5f80 *s) {
    Vt__FUN_002a5f80 *e = &s->vt[2];
    return e->fn((char *)s + e->delta);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

Obj__FUN_002a5f80 *AltDimensionPortal_construct(Obj__FUN_002a5f80 *self, s32 kind, BYREF_PARAM(V3, pos), s32 extra) { BYREF_LOCAL(V3, pos)
    V3 *p;
    s32 n;
    s32 i;
    f32 h;

    ModelEffectActor_construct(self, kind, BYREF_ARG(pos), extra);
    self->vt = D_003C2250;
    p = self->point;
    n = 3;
    do {
        v3_zero(p);
        p++;
        n--;
    } while (n != -1);
    self->fC8 = 1;
    for (i = 0; i < 4; i++) {
        FUN_00180f88(get_model(&self->sub), 0, BYREF_ARG(get_pos(self)), self->angle, i, &self->point[i], &h, 0, self->scale);
    }
    D_003F9941 = 0;
    D_003F9940 = 0;
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    FUN_00181ce8(self);
    return self;
}
