/* FUN_00226168: quadro do SpellProtect: chama a fase atual; fase invalida avisa e encerra. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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

typedef struct Handle { void *p; } Handle;

/* personagens achados em volta do dono */
typedef struct Node {
    struct Node *next;      /* 0x00 */
    char p04[0xC - 4];
    void *obj;              /* 0x0C */
} Node;

/* SpellProtect (nome do RTTI) */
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
    Node *list;             /* 0x30 */
    s32 phase;              /* 0x34: 0 ativo, 1 fim */
    s32 f38;                /* 0x38 */
    s32 f3C;                /* 0x3C */
    s32 f40;                /* 0x40 */
    s32 f44;                /* 0x44 */
    s32 f48;                /* 0x48 */
    Handle h;               /* 0x4C */
    s32 f50;                /* 0x50 */
    void *res;              /* 0x54 */
} Spell;

extern char D_003DD8B8[];

extern void FUN_00224f60(Spell *);
extern void FUN_00226020(Spell *);
extern void debug_print(s32, const char *, ...);

void SpellProtect_v4(Spell *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    switch (self->phase) {
    case 0:
        FUN_00224f60(self);
        break;
    case 1:
        FUN_00226020(self);
        break;
    default:
        debug_print(2, D_003DD8B8);
        ((void (*)(void *))self->vt[2].f)((char *)self + self->vt[2].d);
        break;
    }
}
