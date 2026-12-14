/* FUN_002b3830: construtor derivado de FUN_00188550 (Vec3 por valor): componente em +0x78, le parametros e recursos. */
#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct {
    VE *vtbl;
} Comp;

typedef struct {
    char *vtbl;       /* 0x00 */
    char pad004[0x54];
    f32 f58;          /* 0x58 */
    s32 f5C;          /* 0x5C */
    f32 f60;          /* 0x60 */
    s32 f64;          /* 0x64 */
    s32 f68;          /* 0x68 */
    void *f6C;        /* 0x6C */
    s32 f70;          /* 0x70 */
    char pad074[4];
    Comp comp;        /* 0x78 */
} Obj;

typedef void (*SetFn)(void *, void *);

extern char D_003C07A8[];
extern char D_003F99C0[];
extern char D_003E5B00[];
extern char D_003E5B10[];
extern char D_003E5B20[];
extern char D_003E5B30[];
extern char D_003E5B40[];
extern char D_003F9908[];
extern s32 D_003F736C;

extern void FUN_00188550(Obj *self, void *owner, Vec3 *pos, void *env);
extern void *FUN_002bf378(Comp *c); /* retorno ignorado, mas muda o escalonamento */
extern f32 FUN_00185458(void *env, char *name, s32 i);
extern void *FUN_00176f38(char *group, char *name, s32 warn);
extern s64 FUN_00188fc8(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern void FUN_00181ce8(Obj *self);

static inline void comp_set(Comp *c, s32 k, void *value)
{
    VE *e = &c->vtbl[k];
    ((SetFn)e->f)((char *)c + e->d, value);
}

Obj *FUN_002b3830(Obj *self, void *owner, Vec3 pos, void *env)
{
    char *group;
    void *a;
    void *b;

    FUN_00188550(self, owner, &pos, env);
    self->vtbl = D_003C07A8;
    self->f58 = 0.0f;
    self->f5C = 1;
    self->f6C = 0;
    FUN_002bf378(&self->comp);
    self->f60 = FUN_00185458(env, D_003F99C0, 0) * 12.0f;
    self->f58 = FUN_00185458(env, D_003E5B00, 0);
    group = D_003E5B10;
    a = FUN_00176f38(group, D_003E5B20, 1);
    b = FUN_00176f38(group, D_003E5B30, 1);
    self->f70 = -1;
    self->f6C = FUN_00176f38(D_003F9908, D_003E5B40, 1);
    comp_set(&self->comp, 3, a);
    comp_set(&self->comp, 5, b);
    FUN_00188fd0(self, FUN_00188fc8(self) | (s64)0x2000004200);
    FUN_00181ce8(self);
    self->f64 = D_003F736C;
    self->f68 = 0x96;
    return self;
}
