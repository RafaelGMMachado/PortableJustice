/* FUN_0030ce08: construtor derivado: inicia a base, registra o objeto global e aplica o valor s16. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef unsigned char u8; typedef short s16; typedef int s32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;

__asm__(".extern D_003F9D98, 4");

extern char D_003C6020[];
extern char D_003EA7B0[];
extern char D_003EA7C0[];
extern char D_003EA7D0[];
extern char D_003EA7E0[];
extern Obj *D_003F9D98;

extern Obj *SimpleAnimatedObject_construct_002a3c38(Obj *, char *, char *, char *, char *, V3 *);
extern void FUN_00188fd0(Obj *, s64);
extern s64 actor_get_flags(Obj *);
extern void GameObject_v4(Obj *, s16);
extern void FUN_002a40e0(Obj *, char *, s32);

Obj *boss_WMLeaderFuseCase_construct(Obj *self, s32 unused, s16 value, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    SimpleAnimatedObject_construct_002a3c38(self, D_003EA7B0, D_003EA7C0, D_003EA7D0, D_003EA7E0, &pos);
    self->vt = D_003C6020;
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    D_003F9D98 = self;
    GameObject_v4(self, value);
    FUN_002a40e0(self, D_003EA7E0, 0x1000);
    return self;
}
