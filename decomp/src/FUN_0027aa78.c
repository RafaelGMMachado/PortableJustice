/* FUN_0027aa78: desenha o objeto (matriz pela posicao, escala e dois angulos), um
 * segundo modelo e cria o efeito na cor do tipo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat43 { f32 m[4][3]; } Mat43;
typedef struct C4 { u16 r, g, b, a; } C4;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    VEnt *vt;
    char pad4[0xA4];
    s8 type;    /* 0xA8 */
    char padA9[7];
    void *anim; /* 0xB0 */
    void *tex;  /* 0xB4 */
} Self;

extern C4 D_003F97C8[];
asm(".extern D_003FAA5C, 16");
extern s32 D_003FAA5C;

extern void *lib_memset(void *p, s32 c, s32 n);
extern void FUN_001726d8(C4 *c);
extern void FUN_00172898(void);
extern void FUN_001430c8(Mat43 *m, V3 *p, s32 angle, f32 k);
extern void FUN_00141bf0(Mat43 *m, s32 axis, s32 angle);
extern void gs_send_registers(void *anim, void *tex, s32 a2, V3 *v, Mat43 *m, void *t1, s32 t2, s32 t3, s32 st);
extern void face_sprite_add(V3 *v, f32 f10, f32 scale, s32 b14, s32 b15, s32 b16, s32 x, s32 i18, s32 h1C,
                         s32 h1E);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vcalli(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vcallf(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline V3 *vpos(Self *o) {
    return (V3 *)vcall(o, 1);
}

void PowerUpProp_v24(Self *self) {
    Mat43 m;
    C4 color;
    V3 pos;
    Mat43 *pm = &m;
    V3 *pp;
    s32 r = 0xFF, g = 0xFF, b = 0xFF, a = 0xFF;
    void *anim;
    void *tex;
    f32 k = 1.988971f;

    lib_memset(pm, 0, sizeof(m));
    color = D_003F97C8[0];
    FUN_001726d8(&color);
    pos = *vpos(self);
    pp = &pos;
    FUN_001430c8(pm, pp, 0, vcallf(self, 15));
    anim = vcall(vcall(self, 39), 2);
    tex = vcall(vcall(self, 39), 4);
    pos = *vpos(self);
    gs_send_registers(anim, tex, 1, pp, pm, 0, -1, 0, 0);
    pos = *vpos(self);
    FUN_001430c8(pm, pp, 0, vcallf(self, 15));
    FUN_00141bf0(pm, 2, vcalli(self, 3));
    FUN_00141bf0(pm, 0, 0x609);
    pos = *vpos(self);
    gs_send_registers(self->anim, self->tex, 1, pp, pm, 0, -1, 0, 0);
    FUN_00172898();
    if (self->type == 0) {
        r = 0xD8;
        g = 0x44;
        b = 0;
        a = 0x28;
    } else if (self->type == 1) {
        r = 0;
        g = 0x90;
        b = 0xB8;
        a = 0x28;
    } else if (self->type == 2) {
        r = 0x88;
        g = 0x35;
        b = 0xB8;
        a = 0x28;
    }
    pos = *vpos(self);
    face_sprite_add(pp, 50.0f, k * 12000.0f, r, g, b, a, D_003FAA5C, 0, 2);
}
