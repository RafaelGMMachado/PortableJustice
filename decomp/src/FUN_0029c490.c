#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mtx34;

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct {
    VEntry *vt;
    char p0[0x54];
    char file[0x10];
    char anim1[0x40];
    char anim2[0x40];
    V3 vel;
    s32 fF4;
    s32 fF8;
    char p1[8];
    Mtx34 mtx;
    s32 flags;
    char ref[0x30];
    char sub[0x18];
    s16 f180;
    u8 alpha;
    u8 p2;
    s32 f184;
    f32 scale;
} Obj;

typedef void (*ScaleFn)(void *, f32);

#ifdef __mips__
extern void GameObject_construct_00188550(Obj *, s32, V3, s32);
#else
extern void GameObject_construct_00188550(Obj *, s32, BYREF(V3), s32);
#endif
extern void lib_memset(void *, s32, s32);
extern void StandardModel_construct_002bf378(void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern u64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void lib_strcpy(char *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern void StandardModel_v3(void *, void *);
extern void StandardModel_v5(void *, void *);
#ifdef __mips__
extern void StandardModel_v7(void *, u64);
#else
extern void StandardModel_v7(void *, long long);
#endif
extern void FUN_00181ce8(Obj *);
extern void FUN_0029cf68(Obj *, s32);

extern char D_003BFBF8[];

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

#ifdef __mips__
Obj *Prop_construct_0029c490(Obj *self, V3 pos, char *file, char *anim1, char *anim2, u64 color, s32 flags, Mtx34 *mtx) {
#else
Obj *Prop_construct_0029c490(Obj *self, BYREF_PARAM(V3, pos), char *file, char *anim1, char *anim2, u64 color, s32 flags, Mtx34 *mtx) { BYREF_LOCAL(V3, pos)
#endif
    VEntry *e;
    void *a;
    void *b;

#ifdef __mips__
    GameObject_construct_00188550(self, 0, pos, 0);
#else
    GameObject_construct_00188550(self, 0, BYREF_ARG(pos), 0);
#endif
    self->vt = (VEntry *)D_003BFBF8;
    v3_zero(&self->vel);
    self->fF4 = 0;
    self->fF8 = 0;
    lib_memset(&self->mtx, 0, sizeof(Mtx34));
    self->flags = flags;
    StandardModel_construct_002bf378(self->ref);
    StandardExternalForce_construct_002b6ba8(self->sub);
    self->f180 = 0;
    self->f184 = 0;
    self->scale = 1.0f;
    self->alpha = 0xF0;
    FUN_00188fd0(self, actor_get_flags(self) | 0x1808200);
    e = (VEntry *)((char *)self->vt + 0x30);
    ((ScaleFn)e->f)((char *)self + e->d, 4.0f);
    self->flags |= 1;
    self->mtx = *mtx;
    lib_strcpy(self->file, file);
    lib_strcpy(self->anim1, anim1);
    lib_strcpy(self->anim2, anim2);
    a = lump_get_entry(self->file, self->anim1, 1);
    b = lump_get_entry(self->file, self->anim2, 1);
    StandardModel_v3(self->ref, a);
    StandardModel_v5(self->ref, b);
    StandardModel_v7(self->ref, color);
    if (self->flags & 0x20) {
        FUN_00181ce8(self);
        FUN_00188fd0(self, actor_get_flags(self) | 0x4000000);
    }
    if (self->flags & 2)
        FUN_00188fd0(self, actor_get_flags(self) | 0x1000000);
    FUN_0029cf68(self, 0);
    return self;
}
