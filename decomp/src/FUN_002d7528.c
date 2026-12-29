#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; V3 *(*f)(void *); } VEnt;

typedef struct {
    char pad000[0x164];
    f32 f164;
    s32 f168;
    char pad16C[4];
    s32 f170;
    s32 f174;
} Child;

typedef struct {
    VEnt *vt;
    char pad004[0x194];
    Child *child;
} Obj;

extern void *FUN_0017b380(s32);
extern Child *SimpleAnimatedObject_construct_002a3c38(void *, char *, char *, char *, char *, V3 *);
extern void FUN_002a40e0(Child *, char *, s32);
extern s64 actor_get_flags(Child *);
extern void FUN_00188fd0(Child *, s64);
extern char D_003E7418[];
extern char D_003E7460[];
extern char D_003E7470[];
extern char D_003E7480[];

static inline V3 get_pos(Obj *self)
{
    VEnt *e = &self->vt[1];
    return *e->f((char *)self + e->d);
}

static inline Child *child_new(void *mem, char *a, char *b, char *c, char *d, Obj *self)
{
    V3 pos = get_pos(self);
    return SimpleAnimatedObject_construct_002a3c38(mem, a, b, c, d, &pos);
}

void FUN_002d7528(Obj *self)
{
    void *mem = FUN_0017b380(0x180);

    self->child = child_new(mem, D_003E7418, D_003E7460, D_003E7470, D_003E7480, self);
    self->child->f168 = 1;
    self->child->f174 = 0;
    self->child->f170 = 1;
    self->child->f164 = 1.0f;
    FUN_002a40e0(self->child, D_003E7480, 0x1004);
    FUN_00188fd0(self->child, actor_get_flags(self->child) & ~0x400);
    FUN_00188fd0(self->child, actor_get_flags(self->child) | 0x04001000);
}
