#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj Obj;
typedef struct Self {
    char pad0[0xA8];
    char sub[0x260 - 0xA8];
    Obj **mgr;
    char pad264[0x3DC - 0x264];
    s32 alt;
} Self;

extern char D_003D9E38[];
extern char D_003D9E68[];
extern char D_003D9E98[];
extern char D_003D9ED8[];
extern char D_003F8A80[];
extern char D_003F8A88[];
extern s32 D_003F736C;
extern void debug_print(s32, ...);
extern Obj *lump_get_entry(Obj *, s32, s32);
extern void FUN_00106938(void *, Obj *, s32, f32, f32);
#ifdef __mips__
extern void FUN_00106a88(void *, f32, Obj *, s32);
#else
extern void FUN_00106a88(f32, void *, Obj *, s32);
#endif
extern s32 FUN_001085f8(Obj *);

s32 FUN_001f4ba0(Self *this, s32 id1, s32 id2, s32 mode, s32 arg, Obj **out, f32 f)
{
    Obj *o;
    s32 r;

    if (this->alt) {
        if (!id1)
            return -1;
        o = lump_get_entry(*this->mgr, id1, 1);
        if (!o)
            debug_print(0x800, D_003D9E38, id1, D_003F736C);
    } else {
        if (!id2)
            return -1;
        o = lump_get_entry(*this->mgr, id2, 1);
        if (!o)
            debug_print(0x800, D_003D9E68, id2, D_003F736C);
    }
    if (o) {
        switch (mode) {
        case 0:
            debug_print(0x800000, D_003D9E98, this->alt ? D_003F8A80 : D_003F8A88, this->alt ? id1 : id2, D_003F736C);
            FUN_00106938(this->sub, o, arg, f, f);
            break;
        case 1:
            debug_print(0x800000, D_003D9ED8, this->alt ? D_003F8A80 : D_003F8A88, this->alt ? id1 : id2, D_003F736C);
#ifdef __mips__
            FUN_00106a88(this->sub, f, o, arg);
#else
            FUN_00106a88(f, this->sub, o, arg);
#endif
            break;
        }
    }
    if (out)
        *out = o;
    r = -1;
    if (o)
        r = FUN_001085f8(o);
    return r;
}
