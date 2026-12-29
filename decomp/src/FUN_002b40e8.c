#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

struct Self {
    Obj o;
    char p4[0x5C];
    s32 f60;          /* 0x60 */
    char p64[0x10];
    Mat34 mtx;        /* 0x74 */
    char pA4[8];
    Obj subAC;        /* 0xAC */
    char pB0[0x1C8];
    char spr[4];      /* 0x278 */
};

extern C4 D_003F99C8[];

extern void FUN_00259510(void *, void *);
extern void FUN_00172608(C4 *);
extern void FUN_0017e9c8(s32);
extern void FUN_0017ea10(void);
extern void *StandardModel_v2(void *);
extern void *StandardModel_v4(void *);
extern s32 StandardModel_v6(void *);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
extern void FUN_00172898(void);
extern void FUN_0017ea50(void);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

void HOJGlobe_v24(struct Self *self)
{
    if (self->f60) {
        C4 c = D_003F99C8[0];

        FUN_00172608(&c);
        FUN_0017e9c8(0x46);
        FUN_0017ea10();
        FUN_00259510(self, &self->mtx);
        {
            void *anim = StandardModel_v2(self->spr);
            void *tex = StandardModel_v4(self->spr);
            V3 pos = *VC(V3 *, self, 1);
            void *skin = VC(void *, &self->subAC, 11);
            s32 frame = StandardModel_v6(self->spr);

            gs_send_registers(anim, tex, 0, BYREF_ARG(pos), &self->mtx, skin, frame, 0, 0);
        }
        FUN_00172898();
        FUN_0017ea50();
    }
}
