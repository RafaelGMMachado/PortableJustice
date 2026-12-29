#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj {
    void *vt;
    s16 h4;
    f32 f8;
    f32 fC;
    u8 b10;
    u8 b11;
    f32 f14;
    s32 i18;
    s32 i1C;
    s32 i20;
    s32 i24;
    s32 i28;
    void *p2C;
    s32 i30;
    u32 u34;
    V3 pos;
    s16 h44;
    u8 b46;
    u8 b47;
    u8 b48;
    s64 l50;
} Obj;

extern char D_003B6EB0[];
extern char D_003F7DD0[];
extern char D_003F7DD8[];
extern char D_003F7DE0[];
extern u32 D_003F7280;
extern void IBody_construct_00388848(Obj *);
extern void FUN_00195fe8(Obj *);
extern void FUN_00182440(Obj *);
extern s32 FUN_00188b10(Obj *, char *, s32);
extern void FUN_00258c58(Obj *);
extern s32 FUN_001889d8(Obj *, char *, s32);
extern void FUN_00183e88(Obj *, s32);

Obj *GameObject_construct_00188550(Obj *this, void *p2C, BYREF_PARAM(V3, pos), s32 i30)
{ BYREF_LOCAL(V3, pos)
    s32 i;

    IBody_construct_00388848(this);
    this->vt = D_003B6EB0;
    this->p2C = p2C;
    this->f8 = 24.0f;
    this->fC = 72.0f;
    this->b10 = 25;
    this->b11 = 73;
    this->f14 = 1.0f;
    this->i30 = i30;
    this->h4 = 0;
    this->i18 = 0;
    this->i1C = 0;
    this->i20 = 0;
    this->i24 = 0;
    this->i28 = 0;
    this->u34 = 0;
    this->pos = pos;
    this->h44 = 1;
    this->b46 = 252;
    this->l50 = (s64)2 << 32 | 0x10000;
    this->b47 = 0;
    this->b48 = 0;
    if (!this->p2C)
        this->p2C = D_003F7DD0;
    FUN_00195fe8(this);
    FUN_00182440(this);
    if (FUN_00188b10(this, D_003F7DD8, 0))
        FUN_00258c58(this);
    D_003F7280 = D_003F7280 * 0x19660D + 0x3C6EF35F;
    this->u34 = D_003F7280 >> 16;
    i = 0;
    while (FUN_001889d8(this, D_003F7DE0, i)) {
        FUN_00183e88(this, FUN_001889d8(this, D_003F7DE0, i));
        i++;
    }
    return this;
}
