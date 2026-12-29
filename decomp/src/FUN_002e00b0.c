#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

/* Construtor derivado de FUN_002a3c38: posiciona o objeto, registra-o e toca dois sons (hipótese). */
typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Global {
    char pad0[0x504];
    s32 f504;
    void *f508;
} Global;

typedef struct Obj {
    char *vt;               /* 0x000 */
    char pad4[0x34];
    V3 pos;                 /* 0x038 */
    char pad44[0x124];
    s32 f168;               /* 0x168 */
    char pad16C[0x14];
    s32 f180;
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
    s32 f194;
    s32 som;                /* 0x198 */
} Obj;

extern char D_003C4620[];
extern char D_003E7DB8[];
extern char D_003E7DC8[];
extern char D_003E7E08[];
extern char D_003E7E18[];
extern char D_003E7E28[];
extern char D_003E7E40[];
extern Global *D_003F9AB0;

extern void SimpleAnimatedObject_construct_002a3c38(Obj *, char *, char *, char *, char *, V3 *);
extern void GameObject_v2(Obj *, V3 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a36b8(s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj *boss_Portal_construct(Obj *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 t;

    SimpleAnimatedObject_construct_002a3c38(self, D_003E7DC8, D_003E7E08, D_003E7E18, D_003E7DB8, &pos);
    self->vt = D_003C4620;
    self->f180 = 0;
    self->f184 = 0;
    self->f188 = 0;
    self->f18C = 0;
    self->f190 = 0;
    self->f194 = 0;
    v3_set(&t, self->pos.x, self->pos.y, -8.0f);
    GameObject_v2(self, &t);
    FUN_00188fd0(self, 0x200);
    D_003F9AB0->f508 = self;
    D_003F9AB0->f504 = 0;
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8010 << 22));
    self->f168 = 0;
    {
        void *s = lump_get_entry(D_003E7DC8, D_003E7E28, 1);

        t = self->pos;
        self->som = FUN_001a4640(s, &t, 1.0f);
    }
    FUN_001a36b8(self->som);
    {
        void *s = lump_get_entry(D_003E7DC8, D_003E7E40, 1);

        t = self->pos;
        FUN_001a4640(s, &t, 1.0f);
    }
    return self;
}
