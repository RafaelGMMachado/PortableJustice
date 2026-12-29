/* FUN_002799a0: desenha os dois marcadores (um branco e um verde) na posicao do objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj Obj;
typedef struct ObjVT {
    char p0[8];
    s16 d8; s16 i8; V3 *(*pos)(void *);      /* 0x08 */
} ObjVT;
struct Obj {
    ObjVT *vt;
    char p4[0x90];
    s32 f94;                                 /* 0x94 */
    char p98[0x24];
    s32 fBC;                                 /* 0xBC */
    s32 fC0;                                 /* 0xC0 */
};

extern s32 D_003FAC0C;
extern s32 D_003FAC10;
extern void face_sprite_add(BYREF(V3) v, f32 f10, f32 scale, s32 b14, s32 b15, s32 b16, s32 x, s32 i18, s16 h1C, s32 h1E);

#define POS(o) ((o)->vt->pos((char *)(o) + (o)->vt->d8))

static inline void mark(V3 *p, f32 size, f32 scale, s32 r, s32 g, s32 b, s32 x, s32 *i18) {
    V3 v = *p;
    face_sprite_add(BYREF_ARG(v), size, scale, r, g, b, x, *i18, 0, 2);
}

void ExperienceProp_v24(Obj *self) {
    if (self->f94) {
        f32 size = 50.0f;
        mark(POS(self), size, 4623.0f, 200, 200, 200, self->fBC, &D_003FAC10);
        mark(POS(self), size, 13869.0f, 0, 200, 0, self->fC0, &D_003FAC0C);
    } else {
        f32 size = 50.0f;
        mark(POS(self), size, 3091.0f, 200, 200, 200, self->fBC, &D_003FAC10);
        mark(POS(self), size, 9273.0f, 0, 200, 0, self->fC0, &D_003FAC0C);
    }
}
