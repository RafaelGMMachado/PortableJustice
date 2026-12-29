#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Owner { char pad0[0x21C]; s16 h21C; char pad21E[0x788 - 0x21E]; s32 x788; };

struct Obj {
    s32 x0;
    u32 x4;
    s32 x8;
    s32 xC;
    struct Owner *owner;
    f32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    char pad28[4];
    void *vt;
};

extern char D_003B71C0[];
extern char D_003D2F68[];
struct Rng { u32 seed; };
struct Clock { s32 t; };
extern struct Rng D_003F727C;
extern struct Clock D_003F736C;

void FUN_001ca388(struct Owner *, struct Obj *);
void FUN_001d2718(void *, struct Obj *);
s16 FUN_0019e4e8(s32, s32);
void FUN_0019f428(struct Obj *, s32);
void debug_print(s32, void *, s32, s32);

static inline u32 rnd(void)
{
    D_003F727C.seed = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
    return D_003F727C.seed >> 16;
}

struct Obj *Spell_construct(struct Obj *this, s32 a1, struct Owner *owner, s32 a3, s32 reg)
{
    this->x0 = 0;
    this->vt = D_003B71C0;
    this->x4 = rnd();
    this->xC = a3;
    this->x14 = 1.0f;
    this->x18 = 3;
    this->x8 = a1;
    this->owner = owner;
    this->x1C = D_003F736C.t;
    this->x20 = 0;
    this->x24 = owner->x788;
    if (reg) {
        FUN_001ca388(owner, this);
        FUN_001d2718((char *)this->owner + 0x6F8, this);
        this->owner->h21C = FUN_0019e4e8(this->xC, a1);
        FUN_0019f428(this, 1);
    }
    debug_print(0x40, D_003D2F68, this->xC, D_003F736C.t);
    return this;
}
