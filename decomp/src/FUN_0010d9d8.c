#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((s32 (*)(void *))e->f)((char *)o + e->d); }

typedef struct Self {
    char p0[0x68];
    s16 f68;
    char p6A[0xAE];
    s32 f118;
    s32 f11C;
    s32 f120;
    char p124[4];
    f32 f128;
    f32 f12C;
    f32 f130;
    f32 f134;
    char p138[4];
    s16 f13C;
    s16 f13E;
    s16 f140;
    s16 f142;
    s16 f144;
    char p146[0x1A];
    V3 f160;
    V3 f16C;
    V3 f178;
    V3 f184;
} Self;

extern char D_003C9AA0[];
extern V3 D_006BC8F0;
extern void FUN_00184030(char *, void **, s32);
extern void debug_print(s32, char *, ...);
extern void FUN_00109bb8(Self *);
extern s32 FUN_0010a5e8(Self *);
extern s32 FUN_0010a5f0(Self *);
extern void FUN_00109ca8(Self *, s32, s32);

/* Prende a camera a um objeto achado pelo nome (hipotese), com altura h e tempo t. */
void FUN_0010d9d8(Self *self, char *name, s32 a2, s32 a3, f32 t, f32 f, f32 h)
{
    void *obj[2];
    V3 gap; /* sem uso: acerta o quadro */
    V3 v;
    V3 u;

    FUN_00184030(name, obj, 2);
    if (!obj[0]) {
        debug_print(1, D_003C9AA0, name);
        return;
    }
    FUN_00109bb8(self);
    self->f140 = FUN_0010a5e8(self);
    self->f13C = vint(obj[0], 0x18) - 0x4000;
    self->f142 = FUN_0010a5f0(self);
    self->f13E = self->f68;
    self->f134 = f;
    self->f118 = a3;
    v3_set(&v, 0.0f, -1.0f, 0.0f);
    self->f160 = v;
    v3_set(&v, 0.0f, 1.0f, 0.0f);
    self->f16C = v;
    self->f178 = D_006BC8F0;
    {
        V3 *p = vptr(obj[0], 8);

        v3_set(&u, 0.0f, 0.0f, h);
        v3_add(&v, p, &u);
        self->f184 = v;
    }
    self->f120 = a2;
    self->f12C = t * 0.016666668f;
    self->f128 = 0.0f;
    self->f130 = 0.0f;
    self->f144 = 0;
    self->f11C = 0;
    FUN_00109ca8(self, 4, 0);
}
