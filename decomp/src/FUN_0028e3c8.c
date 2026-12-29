#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F9814, 4");
asm(".extern D_003F9818, 4");

typedef struct { u8 a[8]; s32 b; } T12;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[4];
    s32 f2C;
} Obj28E3C8;
extern char D_003E4608[];
extern void *D_003F9814;
extern void *D_003F9818;

void FUN_00155c80(T12 *, f32, s32, s32, s32, s32);
void *lump_get_entry(void *, void *, s32);
void FUN_001a4640(void *, T12 *, f32);
void FUN_001a4038(s32);

void RainingArrowEffect_v5(Obj28E3C8 *arg0, T12 *arg1) {
    T12 sp0;
    void *p;

    if (arg0->f24 != 0) {
        sp0 = *arg1;
        FUN_00155c80(&sp0, 1.5f, 0, 0, 0, 0);
        p = lump_get_entry(D_003E4608, D_003F9818, 1);
        sp0 = *arg1;
        FUN_001a4640(p, &sp0, 1.0f);
    }
    p = lump_get_entry(D_003E4608, D_003F9814, 1);
    sp0 = *arg1;
    FUN_001a4640(p, &sp0, 1.0f);
    FUN_001a4038(arg0->f2C);
    arg0->f2C = -1;
}
