/* FUN_002ff0b0: atualizacao de um gerador que cria um inimigo a cada 60 quadros (hipotese). */
#include "../include/function_names.h"
asm(".extern D_003F9CE8, 8");
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Sub {
    VEnt *vt;
} Sub;

typedef struct Obj {
    VEnt *vt;
    char pad4[0x1C];
    char f20[0x20];
    s64 f40;
} Obj;

typedef struct Self {
    VEnt *vt;
    char pad4[0xE8];
    s32 fEC;
    s32 fF0;
} Self;

typedef V3 *(*PosFn)(void *);
typedef s32 (*KindFn)(void *);
typedef Sub *(*GetFn)(void *);
typedef void (*AddFn)(void *, Obj *, s32);

#define VE(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define THIS(o, off) ((char *)(o) + VE(o, off)->delta)

extern s32 D_003F7EA8;
extern struct { s32 v; } D_003F7604;
extern s32 D_003E9790[];
extern char *D_003F9CE8[2];
extern struct { void *head; } D_003FBDA0; /* cabeca de lista (hipotese); como char [] a ordem dos argumentos muda */
extern f32 FUN_00188c88(Self *);
extern Obj *FUN_001846f0(char *, V3 *, s32, s32);
extern void FUN_00174bc8(void *, void *, Obj *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00181ce8(Obj *);
extern s32 FUN_00188c60(Self *);
extern void FUN_002caaf0(Obj *, s32);
extern void FUN_001a5e98(void);
extern void FUN_00139e98(f32, Obj *);
extern void FUN_00182110(Self *);
extern void FUN_002ff2e0(Self *, s32);

void FUN_002ff0b0(Self *self)
{
    D_003F7EA8 = 0;
    if (self->fEC < 0)
        self->fEC = 0x3C;
    if (self->fF0 < 0)
        self->fF0 = 0;
    if (--self->fEC == 0) {
        V3 pos;
        s32 i;
        char **entry;
        s32 kind;
        Obj *o;
        Sub *a;
        Sub *b;

        self->fEC = -1;
        i = (FUN_00188c88(self) < 0.5f) ? 0 : 1;
        entry = &D_003F9CE8[i];
        pos = *((PosFn)VE(self, 8)->fn)(THIS(self, 8));
        kind = ((KindFn)VE(self, 0x18)->fn)(THIS(self, 0x18));
        o = FUN_001846f0(*entry, &pos, kind, 0);
        o->f40 = (o->f40 & 0xFF03FFFFFFFFFFFFLL) | ((s64)0x8000 << 39);
        FUN_00174bc8(&D_003FBDA0, o->f20, o);
        a = ((GetFn)VE(o, 0x120)->fn)(THIS(o, 0x120));
        b = ((GetFn)VE(a, 0x38)->fn)(THIS(a, 0x38));
        ((AddFn)VE(b, 0x28)->fn)(THIS(b, 0x28), o, 1);
        FUN_00188fd0(o, actor_get_flags(o) | ((((s64)0x8000 << 17) | 0x8000) << 11));
        FUN_00181ce8(o);
        FUN_002caaf0(o, FUN_00188c60(self) & 1);
        FUN_001a5e98();
        FUN_00139e98(0.08f, o);
        if (++self->fF0 == D_003E9790[D_003F7604.v - 1])
            FUN_00182110(self);
    }
    D_003F7EA8 = 1;
    FUN_002ff2e0(self, 1);
}
