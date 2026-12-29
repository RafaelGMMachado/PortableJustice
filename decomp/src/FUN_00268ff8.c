#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;
typedef struct {
    f32 x;
    f32 y;
    s32 z;
    s32 t;
} Part;

typedef struct {
    void *vt;
    char p0[0x1C];
    char pos[0xC];
    char *name;
    char p1[0x28];
    Part parts[6];
    char sub[0x38];
    s32 fF0;
    s32 fF4;
    char p2[0x48];
    char a140[0xC0];
    char a200[0x78];
    s32 f278;
    char p3[4];
    volatile u16 f280;
    char p4[2];
    s32 f284;
    char p5[8];
    s32 f290;
    char p6[0x28];
    s32 f2BC;
} Obj;

extern void GameObject_construct_00188550(Obj *, s32, BYREF(V3), s32);
extern void FUN_00268fa8(Part *);
extern void FUN_00268fc0(void *);
extern void FUN_0018b700(void *);
extern void FUN_00269288(Obj *);
extern u64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void FUN_00181ce8(Obj *);
extern f32 FUN_00188c88(Obj *);
extern u32 FUN_00188c60(Obj *);
extern void FUN_00172a08(void *);
extern s32 lib_strcasecmp(char *, char *);
extern void FUN_00174bc8(void *, void *, Obj *);

extern char D_003BC970[];
extern s32 D_003F736C;
extern u16 D_003F945C;
extern volatile s32 D_003F9460;
extern s32 D_003F9458;
extern char D_003F9468[];
extern char D_003E3098[];
extern s32 D_006C76F8[];

#ifdef __mips__
asm(".extern D_003F736C, 16");
asm(".extern D_003F945C, 2");
asm(".extern D_003F9460, 4");
asm(".extern D_003F9458, 4");
#endif

Obj *Weather_construct(Obj *self, s32 a1, BYREF_PARAM(V3, pos), s32 i30) { BYREF_LOCAL(V3, pos)
    s32 i;
    Part *p;

    GameObject_construct_00188550(self, a1, BYREF_ARG(pos), i30);
    self->vt = D_003BC970;
    {
        Part *q = self->parts;
        s32 n = 5;
        do {
            FUN_00268fa8(q++);
            n--;
        } while (n != -1);
    }
    FUN_00268fc0(self->sub);
    FUN_0018b700(self->a140);
    FUN_0018b700(self->a200);
    FUN_00269288(self);
    FUN_00188fd0(self, actor_get_flags(self) | 0xA00200);
    FUN_00181ce8(self);
    for (i = 0; i < 6; i++) {
        self->parts[i].x = 2.0f * (FUN_00188c88(self) + -0.5f);
        self->parts[i].y = 2.0f * (FUN_00188c88(self) + -0.5f);
        self->parts[i].z = 0;
        {
            s32 k = FUN_00188c60(self) % 120 + 0x78;
            self->parts[i].t = D_003F736C + k;
        }
    }
    FUN_00172a08(self->sub);
    self->fF0 = 0;
    {
        f32 r = FUN_00188c88(self);
        self->f284 = 0;
        self->fF4 = D_003F736C + self->f290 / 2 + (s32)(r * (f32)self->f290);
    }
    D_003F945C = 0;
    D_003F9460 = 0;
    if (*(volatile s32 *)&self->f278) {
        D_003F9460 = 1;
        D_003F945C = self->f280;
        {
            f32 r = FUN_00188c88(self) + -0.5f;
            self->f284 = (s32)((f32)(D_003F736C + self->f278) + r * (f32)self->f278);
        }
    }
    if (!lib_strcasecmp(self->name, D_003F9468) || !lib_strcasecmp(self->name, D_003E3098))
        self->f2BC = 1;
    else
        self->f2BC = 0;
    FUN_00174bc8(&D_006C76F8[D_003F9458], self->pos, self);
    D_003F9458++;
    return self;
}
