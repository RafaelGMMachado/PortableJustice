#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Src {
    u8 pad0[0xAC];
    u32 kind;      /* 0xAC */
} Src;

typedef struct Obj {
    s32 f0;
    s32 f4;
    char *vt;      /* 0x08 */
    s32 time;      /* 0x0C */
    s32 x;         /* 0x10 */
    s32 y;         /* 0x14 */
    s32 w;         /* 0x18 */
    s32 h;         /* 0x1C */
    Src *src;      /* 0x20 */
} Obj;

extern char D_003B4238[];
extern struct { s32 v; } D_003F736C;
extern char D_004D50A8[];
extern void Effect_construct(Obj *, void *);
extern void EffectPickupBoost_destroy(Obj *, s32);
extern void FUN_0026b4b0(Src *, s32 *, s32 *, s32 *, s32 *);
extern void FUN_0018b530(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);

Obj *EffectPickupBoost_construct(Obj *self, void *actor, Src *src)
{
    Effect_construct(self, actor);
    self->vt = D_003B4238;
    self->time = D_003F736C.v;
    self->src = src;
    if (src->kind >= 6) {
        if (self)
            EffectPickupBoost_destroy(self, 3);
    } else {
        FUN_0026b4b0(src, &self->x, &self->y, &self->w, &self->h);
        self->h /= 2;
        FUN_0018b530(D_004D50A8, self->x, self->y, self->w, self->h, self->x, self->y, self->w, 35.0f, 35.0f, 0.0f, self->h, 1, 1, 7, 0);
    }
    return self;
}
