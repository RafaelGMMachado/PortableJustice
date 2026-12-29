#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

/* Construtor derivado de FUN_00253430: objeto com uma luz; o tipo vem do nome (hipótese). */
typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Color {
    s16 r, g, b, a;
} Color;

typedef struct Light {
    struct Light *next;
    struct Light *prev;
    u8 f8;
    u8 f9;
    Color cur;          /* 0x0A */
    Color base;         /* 0x12 */
    f32 range;          /* 0x1C */
    f32 inv;            /* 0x20 */
    f32 base_range;     /* 0x24 */
    f32 base_inv;       /* 0x28 */
    s32 f2C;
    V3 pos;             /* 0x30 */
} Light;

typedef struct Obj {
    char *vt;           /* 0x00 */
    char pad4[0xA4];
    s32 fA8;            /* 0xA8 */
    s32 fAC;            /* 0xAC */
    s32 fB0;
    Light sub;          /* 0xB4 */
    s16 fF0;            /* 0xF0 */
} Obj;

extern char D_003BCC58[];
extern char D_003E3250[];
extern char D_003F9610[];
extern char D_003F9618[];
extern char D_003F9620[];
extern char D_003F9628[];
extern char D_003F9630[];

extern void ActionProp_construct(Obj *, char *, V3 *);
extern void FUN_00173128(Light *);
extern s32 FUN_00165ac8(void);
extern s32 lib_strstr(char *, char *);
extern void FUN_0026b4b0(Obj *, s32 *, s32 *, s32 *, s32 *);
extern void FUN_002537d8(Obj *);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f; v->y = 0.0f; v->z = 0.0f;
}

static inline void light_init(Light *l, V3 pos, f32 range, s32 r, s32 g, s32 b, s32 a)
{
    f32 inv = 1.0f / (range * range);

    v3_zero(&l->pos);
    l->f9 = 0;
    *&l->pos = pos;
    l->range = range;
    *&l->inv = inv;
    l->cur.a = a;
    l->f2C = 0;
    l->cur.r = r;
    l->base.a = a;
    l->cur.g = g;
    l->base_range = range;
    l->cur.b = b;
    l->base.r = r;
    l->base_inv = inv;
    l->f8 = 0;
    l->base.g = g;
    l->base.b = b;
    l->next = 0;
    l->prev = 0;
    FUN_00173128(l);
}

Obj *BoostProp_construct(Obj *self, char *name, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    ActionProp_construct(self, name, &pos);
    self->vt = D_003BCC58;
    light_init(&self->sub, pos, 60.0f, 0xFF, 0xFF, 0x20, -0x10);
    self->fA8 = FUN_00165ac8();
    if (lib_strstr(name, D_003F9610))
        self->fAC = 0;
    else if (lib_strstr(name, D_003F9618))
        self->fAC = 1;
    else if (lib_strstr(name, D_003E3250))
        self->fAC = 2;
    else if (lib_strstr(name, D_003F9620))
        self->fAC = 3;
    else if (lib_strstr(name, D_003F9628))
        self->fAC = 4;
    else if (lib_strstr(name, D_003F9630))
        self->fAC = 5;
    FUN_0026b4b0(self, &a, &b, &c, &d);
    self->fF0 = 0;
    self->sub.base.r = a;
    self->sub.cur.r = a;
    self->sub.base.g = b;
    self->sub.cur.g = b;
    self->sub.base.b = c;
    self->sub.cur.b = c;
    FUN_002537d8(self);
    return self;
}
