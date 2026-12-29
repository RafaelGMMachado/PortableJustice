/* Desvanece uma cor (RGB por tipo de efeito) pelo tempo e a envia ao objeto do handle; destroi-se
   quando o prazo vence. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    char pad0[4];
    s32 handle;     /* 0x04 */
    VEnt *vt;       /* 0x08 */
    s32 time;       /* 0x0C */
    s32 kind;       /* 0x10 */
} Self;

extern s32 D_003F736C;
extern Obj *handle_target(void *);

s32 EffectPowerUp_v2(Self *self)
{
    f32 t = (f32)(D_003F736C - self->time) / 21.0f;
    s32 r;
    s32 g;
    s32 b;
    Obj *o;
    Obj *p;

    if (self->kind == 0) {
        r = t * 184.0f;
        g = t * 105.0f;
        b = t * 0.0f;
    } else if (self->kind == 1) {
        r = t * 0.0f;
        g = t * 144.0f;
        b = t * 184.0f;
    } else if (self->kind == 2) {
        r = t * 136.0f;
        g = t * 84.0f;
        b = t * 184.0f;
    } else {
        if (self != 0) {
            self->vt[21].fn((char *)self + self->vt[21].d, 3);
        }
        return 0;
    }

    o = handle_target(&self->handle);
    p = ((Obj *(*)())o->vt[39].fn)((char *)o + o->vt[39].d);
    p->vt[13].fn((char *)p + p->vt[13].d, r | (g << 8) | (b << 16) | 0x28000000);
    if (self->time + 0x15 < D_003F736C) {
        if (self != 0) {
            self->vt[21].fn((char *)self + self->vt[21].d, 3);
        }
    }
    return 1;
}
