/* FUN_00246348 (SpellBCPowerKick): espera o fim da animacao de preparo, comeca o laco de chutes e aplica o golpe
   no evento. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8C14, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x318];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellBCPowerKick {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 ev;                 /* 0x38 */
    s32 snd;                /* 0x3C */
    void *anim;             /* 0x40 */
} SpellBCPowerKick;

extern char D_003E0540[], D_003E04F8[];
extern s32 D_003F736C;
extern char *D_003F8C14;

extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern void FUN_00245e58(SpellBCPowerKick *, s32);
extern f32 FUN_00245c40(s32);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_00246030(SpellBCPowerKick *, s32);

void FUN_00246348(SpellBCPowerKick *self)
{
    if (D_003F736C >= self->tEnd - 1) {
        self->tEnd = D_003F736C + FUN_001f4ba0(self->o, D_003E0540, D_003E04F8, 1, 0x803, &self->anim, 0.05f);
        FUN_00245e58(self, 0);
        self->ev = FUN_00108660(self->anim, 3, FUN_00245c40(self->o->f3DC));
        
        self->state = 1;
    }
    if (self->ev && !FUN_00108860(self->o->pool, self->anim, self->ev, 1))
        FUN_00246030(self, 0);
}
