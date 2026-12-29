/* FUN_00224860: atualiza o SpellPolymorph (FUN_002242b8), toca o som no primeiro quadro e termina quando
   passa da duracao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8D04, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

/* luz ligada na grade do cenario */
typedef struct Light {
    struct Light *next;     /* 0x00 */
    struct Light *prev;     /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 r0, g0, b0, a0;     /* 0x0A */
    s16 r1, g1, b1, a1;     /* 0x12 */
    char p1A[2];
    f32 rad0, inv0;         /* 0x1C */
    f32 rad1, inv1;         /* 0x24 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Light;

/* SpellPolymorph (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *obj;             /* 0x10 */
    s32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x2C - 0x1C];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 onda */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    Light light;            /* 0x3C */
    f32 radius;             /* 0x78 */
    s32 hits;               /* 0x7C */
} Spell;

extern char *D_003F8D04;
extern s32 D_003FB404;

extern void FUN_002242b8(Spell *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);

void FUN_00224860(Spell *self)
{
    FUN_002242b8(self);
    if (self->time == 1)
        FUN_001a43f8(lump_get_entry(*self->obj->names, D_003F8D04, 1), self->obj, 1.0f);
    if (self->time > D_003FB404)
        ((void (*)(void *))self->vt[2].f)((char *)self + self->vt[2].d);
}
