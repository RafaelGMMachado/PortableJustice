#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Obj {
    char base[8];
    void *vt;       /* 0x08 */
    s32 tm;         /* 0x0C */
    f32 a;          /* 0x10 */
    f32 b;          /* 0x14 */
    s16 t;          /* 0x18 */
    s16 d;          /* 0x1A */
    s16 e;          /* 0x1C */
} Obj;

extern char D_003B3FD0[];
extern s32 D_003F736C[1];
extern void Effect_construct(Obj *, char *);

Obj *EffectRegenerate_construct(Obj *self, char *actor, f32 a, f32 b, f32 c, s16 d, s16 e) {
    Effect_construct(self, actor);
    self->a = a;
    self->vt = D_003B3FD0;
    self->b = b;
    self->d = d;
    self->e = e;
    self->tm = 0;
    self->t = 0;
    if (0.0f <= c)
        self->tm = D_003F736C[0] + (s32)(c * 60.0f);
    return self;
}
