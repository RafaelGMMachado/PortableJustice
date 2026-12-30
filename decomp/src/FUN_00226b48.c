/* FUN_00226b48 (SpellFlurryoffists): quadro da magia: mira, conta o tempo e, a cada evento da animacao, aplica um soco
   e marca o seguinte. Nomes sao hipoteses. */

#include "../include/function_names.h"
asm(".extern D_003F8D4C, 4");

#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x10C];       /* 0x0A8 */
    struct Node *lock;      /* 0x1B4 */
    char p1B8[0xA8];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x18];
    s32 f3F8;               /* 0x3F8 */
    char p3FC[0x330];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 f4, f8;
    Actor *obj;             /* 0x0C */
} Node;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellFlurryoffists {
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
    s32 count;              /* 0x30 */
    s32 frames;             /* 0x34 */
    s32 hit;                /* 0x38 */
    f32 time[7];            /* 0x3C: instante de cada soco */
    s32 event;              /* 0x58 */
    void *anim;             /* 0x5C */
} SpellFlurryoffists;

typedef SpellFlurryoffists Self;

extern s32 FUN_00108660(void *, s32, f32);

extern s32 FUN_00108860(void *, void *, s32, s32);

#ifdef __mips__
extern void FUN_001f4d80(void *, f32, s32, f32, s32, f32, s64, s32);
#else
extern void FUN_001f4d80(void *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif

extern void *lump_get_entry(char *, char *, s32);

extern s32 FUN_001a43f8(void *, void *, f32);

extern char *D_003F8D4C;

extern void FUN_00226c68(Self *);

/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)

#ifdef __mips__
void SpellFlurryoffists_v4(Self *self, V3 pos)
#else
void SpellFlurryoffists_v4(Self *self, BYREF_PARAM(V3, pos))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
#ifdef __mips__
    FUN_001f4d80(self->o, 0.0f, self->o->f3DC, 200.0f, 1, 0.0f, (s64)0x8000 << 21, 0);
#else
    FUN_001f4d80(self->o, self->o->f3DC, 1, (s64)0x8000 << 21, 0, 0.0f, 200.0f, 0.0f);
#endif
    self->count++;
    if (self->count > self->frames)
        spell_end(self);
    if (self->event && !FUN_00108860(self->o->pool, self->anim, self->event, 1)) {
        if (!self->hit)
            FUN_001a43f8(lump_get_entry(self->o->names[0], D_003F8D4C, 1), self->o, 1.0f);
        FUN_00226c68(self);
        if (self->hit < 7) {
            self->hit++;
            self->event = FUN_00108660(self->anim, 3, self->time[self->hit]);
        }
    }
}
