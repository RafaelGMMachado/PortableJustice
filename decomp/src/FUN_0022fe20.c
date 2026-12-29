/* FUN_0022fe20 (SpellDome): no evento da animacao cria o escudo e toca o som; no fim dela, encerra a magia.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8E40, 4");

#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct SpellDome {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    struct Clip *anim;      /* 0x30 */
    s32 event;              /* 0x34 */
} SpellDome;

typedef SpellDome Self;

typedef struct Clip { s32 f0; s32 frames; } Clip;

extern char *D_003F8E40;
extern char D_003F8980[];
extern char D_003D8EB0[];
extern char D_003D8ED0[];
extern s32 FUN_001e9310(Actor *, f32, f32, f32);

extern S32Ref D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* encerra a magia */
static inline void end(Self *self) { VE *e = &self->vt[2]; ((PFV)e->f)((char *)self + e->d); }

/* nivel da magia: o global de teste vale so de 1 a 5 */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.v >= 1 && D_003F7F60.v <= 5)
        return D_003F7F60.v;
    return l;
}

/* valor do poder no nivel atual */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline void sound(Self *self, char *name)
{
    FUN_001a43f8(lump_get_entry(self->o->names[0], name, 1), self->o, 1.0f);
}

void SpellDome_v4(Self *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    if (self->event && !FUN_00108860(self->o->pool, self->anim, self->event, 1)) {
        self->event = 0;
        {
            Actor *o = self->o;

            FUN_001e9310(o, stat(self, D_003F8980) * 12.0f, stat(self, D_003D8EB0), stat(self, D_003D8ED0));
        }
        sound(self, D_003F8E40);
    }
    if (self->o->fAE & 0x80)
        end(self);
}
