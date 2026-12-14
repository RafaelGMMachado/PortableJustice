#include "../include/common.h"

asm(".extern D_003F98E0, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    char pad0[0x40];
    u64 lo : 50;
    u64 id : 6;
    u64 hi : 8;
} Obj;

typedef struct Count { s32 n; } Count;
extern Count D_003F98E0;
extern char D_006CA758[][4];
extern void *FUN_0017b380(s32);
extern Obj *FUN_002a0340(void *, V3 *, void *);
extern void FUN_0025a200(char *, Obj *);

static inline void set_id(Obj *o, u8 id) { o->id = id; }

Obj *FUN_002a0e30(V3 *pos, void *arg)
{
    V3 p = *pos;
    Obj *o;

    o = FUN_002a0340(FUN_0017b380(0x78), &p, arg);
    set_id(o, D_003F98E0.n);
    FUN_0025a200(D_006CA758[D_003F98E0.n], o);
    D_003F98E0.n++;
    return o;
}
