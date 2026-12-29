#include "../include/function_names.h"
#include "../include/common.h"

/* `owner` é reaproveitado para guardar o alfa da cor (o asm usa o mesmo registrador). */
typedef unsigned int uptr __attribute__((mode(__pointer__)));
typedef struct { f32 x, y, z; } V3;
typedef struct Obj {
    s32 f0, f4;
    void *vt;
    s32 fC, f10;
    V3 col;         /* 0x14 */
    V3 f20;
    V3 f2C;
    char em[0x40];  /* 0x38 */
} Obj;
extern char D_003B8268[];
extern void Effect_construct(Obj *, void *);
extern void Power_GlowOscillator_construct(void *, void *, u32, s32, s32, s32, s32, f32);
extern void FUN_001f62b0(void *, u32);
extern void FUN_001f61d8(void *, s32, s32);
extern void FUN_001f6260(void *, f32);
static inline void v3zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }
static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

Obj *Power_EffectSwapPlayer_construct(Obj *self, uptr owner)
{
    void *em;
    V3 c;
    Effect_construct(self, (void *)owner);
    self->vt = D_003B8268;
    v3zero(&self->col);
    v3zero(&self->f20);
    v3zero(&self->f2C);
    em = self->em;
    Power_GlowOscillator_construct(em, (void *)owner, 0x5000000, 3, 10, 0, 1, 1.0f);
    owner = 0x5000000;
    self->fC = 0;
    self->f10 = 60;
    v3set(&c, 180.0f, 180.0f, 180.0f);
    self->col = c;
    FUN_001f62b0(em, (s32)self->col.x | ((s32)self->col.y << 8) | ((s32)self->col.z << 16) | (u32)owner);
    FUN_001f61d8(em, 10, 20);
    FUN_001f6260(em, *(f32 *)((char *)em + 0x10) * 0.25f);
    return self;
}
