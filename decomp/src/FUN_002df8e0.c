#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef void (*PFF)(void *, f32);

typedef struct { f32 x, y, z; } V3;

typedef struct Sub { char *vt; } Sub;

typedef struct Obj {
    char *vt;               /* 0x000 */
    char pad4[0x34];
    f32 x;                  /* 0x038 */
    f32 y;                  /* 0x03C */
    char pad40[0x64];
    Sub sub;                /* 0x0A4 */
    char padA8[0xC0];
    s32 f168;
    char pad16C[0x14];
    s32 f180, f184, f188, f18C, f190;
    s32 f194;
} Obj;

typedef struct Mgr {
    char pad[0x504];
    Obj *current;
    s32 f508;
} Mgr;

extern struct { Mgr *mgr; } D_003F9AB0;
extern char D_003E7DA8[];
extern char D_003C4798[];
extern char D_003E7DB8[];
extern char D_003E7DC8[];
extern char D_003E7DD8[];

void SimpleAnimatedObject_construct_002a3e80(Obj *self, char *name, BYREF(V3) pos, s32 a);
s64 actor_get_flags(Obj *self);
void FUN_00188fd0(Obj *self, s64 flags);
void GameObject_v2(Obj *self, V3 *v);
void FUN_002a40e0(Obj *self, char *name, s32 a);
void FUN_00127298(Obj *self);
void *lump_get_entry(char *a, char *b, s32 c);
s32 FUN_001a43f8(void *mgr, Obj *self, f32 vol);
void FUN_001a36b8(s32 id);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void sub_set(Sub *s, f32 v)
{
    VE *e = (VE *)(s->vt + 0x50);
    ((PFF)e->f)((char *)s + e->d, v);
}

static inline void set_current(Mgr *m, Obj *o) { m->current = o; m->f508 = 0; }

Obj *boss_PortalBall_construct(Obj *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 tmp;

    SimpleAnimatedObject_construct_002a3e80(self, D_003E7DA8, BYREF_ARG(pos), 0);
    self->f194 = -1;
    self->vt = D_003C4798;
    self->f180 = 0;
    self->f184 = 0;
    self->f188 = 0;
    self->f18C = 0;
    self->f190 = 0;
    set_current(D_003F9AB0.mgr, self);
    FUN_00188fd0(self, actor_get_flags(self) | (s64)0x204000000);
    sub_set(&self->sub, -20.0f);
    v3set(&tmp, self->x, self->y, -17.0f);
    GameObject_v2(self, &tmp);
    FUN_002a40e0(self, D_003E7DB8, 0x1001);
    self->f168 = 0;
    FUN_00127298(self);
    self->f194 = FUN_001a43f8(lump_get_entry(D_003E7DC8, D_003E7DD8, 1), self, 1.0f);
    FUN_001a36b8(self->f194);
    return self;
}
