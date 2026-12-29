/* FUN_00226068: desenha o escudo do SpellProtect na posicao do dono e leva a luz junto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8D10, 4");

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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

typedef struct Info { V3 v[4]; } Info;

/* luz temporaria (FUN_00150380, 0xC8 bytes) */
typedef struct LightObj {
    char p00[0x58];
    Light light;            /* 0x58 */
} LightObj;

extern void *D_003F8D10;

extern Info FUN_00189318(Owner *, s32);
extern void gs_send_registers(void *, void *, s32, V3 *, Info *, s32, s32, s32, s32);
extern LightObj *handle_target(Handle *);
extern void FUN_00173298(Light *);

static inline void light_move(LightObj *o, V3 *p)
{
    o->light.pos = *p;
    FUN_00173298(&o->light);
}

static inline void handle_move(Handle *h, V3 *p)
{
    if (h->p)
        light_move(handle_target(h), p);
}

void SpellProtect_v5(Spell *self)
{
    Info info;
    V3 p;

    if (self->f48 && self->res && D_003F8D10) {
        info = FUN_00189318(self->obj, 0);
        p = *o_pos(self->obj);
        gs_send_registers(self->res, D_003F8D10, 0, &p, &info, 0, -1, 0, 0);
        if (self->f40) {
            v3_set(&p, info.v[3].x, info.v[3].y, info.v[3].z);
            handle_move(&self->h, &p);
        }
    }
}
