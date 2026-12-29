/* FUN_001124c0: desenha o marcador animado sobre o objeto e guarda a posição (hipótese). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct { u16 r, g, b, a; } C4;
/* No original e um vetor local de 8 (s32 tex[8] = {...} em C++). Campos soltos com literal composto dao o
 * mesmo codigo em C: um temporario preenchido e depois copiado inteiro. */
typedef struct { s32 t0, t1, t2, t3, t4, t5, t6, t7; } Textures;

typedef struct Obj {
    VE *vt;                 /* 0x000 */
    char p4[0x8C];
    f32 size;               /* 0x090 */
    f32 rate;               /* 0x094 */
    char p98[0x8];
    char node[0x30];        /* 0x0A0 */
    V3 mark;                /* 0x0D0 */
} Obj;

typedef V3 *(*PosFn)(void *);

extern s32 D_003F736C;
extern C4 D_003F6E78[];
extern s32 D_003FAA5C, D_003FAC0C, D_003FAC10, D_003FAC14, D_003FAC18, D_003FAC1C, D_003FAC20, D_003FAC24;
extern void *D_003FC0B8;
extern void *D_003FC0BC;

extern void *lib_memset(void *dst, s32 c, s32 n);
extern void FUN_001430c8(Mat *m, BYREF(V3) pos, s16 angle, f32 scale);
extern void FUN_001726d8(C4 *c);
extern void FUN_00172710(void);
extern void FUN_0017e9c8(s32);
extern void gs_send_registers(void *model, void *tex, s32 a2, BYREF(V3) pos, Mat *m, void *color, s32 layer, s32 t3, s32 st);
extern void FUN_00172898(void);
extern void FUN_0017ea50(void);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_00173298(void *);

static inline V3 *pos_ptr(Obj *o) {
    VE *e = &o->vt[1];
    return ((PosFn)e->f)((char *)o + e->d);
}

void FUN_001124c0(Obj *self) {
    Mat m;
    V3 pos;
    Textures tex;
    Mat *pm = &m;

    lib_memset(pm, 0, sizeof(m));
    pos = *pos_ptr(self);
    tex = (Textures){ D_003FAA5C, D_003FAC0C, D_003FAC10, D_003FAC14, D_003FAC18, D_003FAC1C, D_003FAC20, D_003FAC24 };
    {
        C4 tint = D_003F6E78[0];

        pos.z += self->size * 80.0f + 44.686428f;
        FUN_001430c8(pm, BYREF_ARG(pos), (s16)(D_003F736C * 60 * 4.0f), self->size * 1.5f);
        FUN_001726d8(&tint);
    }
    FUN_00172710();
    FUN_0017e9c8(0x40);
    gs_send_registers(D_003FC0BC, D_003FC0B8, 1, BYREF_ARG(pos), pm, 0, -1, 0, 0);
    FUN_00172898();
    FUN_0017ea50();
    face_sprite_add(BYREF_ARG(pos), 50.0f, self->size * (self->rate * 5029.0f + 39299.328125f), 0x20, 0x20, 0x80, 0x40, tex.t0, D_003F736C * 120, 3);
    self->mark = pos;
    self->mark.z -= self->size * 80.0f;
    FUN_00173298(self->node);
}
