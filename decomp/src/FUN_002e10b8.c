/* FUN_002e10b8: construtor derivado: inicia a base, a vtable e os bits de 64 bits. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef unsigned char u8; typedef int s32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; u8 p4[0x164]; s32 f168; } Obj;

extern char D_003C44A8[];
extern char D_003E7DB8[];
extern char D_003E7DC8[];
extern char D_003E7E08[];
extern char D_003E7E18[];

extern Obj *SimpleAnimatedObject_construct_002a3c38(Obj *, char *, char *, char *, char *, V3 *);
extern void FUN_00188fd0(Obj *, s64);
extern s64 actor_get_flags(Obj *);
extern void FUN_002a40e0(Obj *, char *, s32);
extern void FUN_00127298(Obj *);

Obj *boss_StaticTesseract_construct(Obj *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    SimpleAnimatedObject_construct_002a3c38(self, D_003E7DC8, D_003E7E08, D_003E7E18, D_003E7DB8, &pos);
    self->vt = D_003C44A8;
    FUN_00188fd0(self, 0x200);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8010 << 22));
    FUN_002a40e0(self, D_003E7DB8, 0x1001);
    self->f168 = 0;
    FUN_00127298(self);
    return self;
}
