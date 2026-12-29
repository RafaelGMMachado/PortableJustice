/* FUN_002349f0 (SkillSledgeHammer): so usa a habilidade se o personagem ainda nao tem o efeito.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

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

typedef struct Self Self;

extern void *Power_EffectGLHammer_type(void);
extern s32 Skill_v3(Self *, Actor *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }

s32 SkillSledgeHammer_v3(Self *self, Actor *hero, s32 arg)
{
    char *l = o_150(hero);
    s32 r;

    {
        VE *e = VENT(l, 0x20);
        char *t = l + e->d;

        r = ((s32 (*)(void *, void *))e->f)(t, Power_EffectGLHammer_type());
    }
    if (r)
        return 0;
    return Skill_v3(self, hero, arg);
}
