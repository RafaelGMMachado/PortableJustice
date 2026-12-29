/* FUN_00217168 (SpellPowerKick): solta os dois rastros do chute, com a duracao da animacao.
   Nomes sao hipoteses. */
#include "../include/common.h"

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

typedef struct SpellPowerKick {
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
} SpellPowerKick;

extern s32 FUN_001085f8(void *);
#ifdef __mips__
extern void FUN_00122e68(Actor *, s32, s32, s32, s32, f32, s32, s32, s32, f32, f32, s32);
#else
extern void FUN_00122e68(Actor *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#endif

void FUN_00217168(SpellPowerKick *self, s32 last)
{
    if (!last) {
        {
            Actor *o = self->o;

#ifdef __mips__
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 17, 7, 1000, 0.2f, 128, 128, 50, 0.1f, 0.5f, 8);
#else
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 17, 7, 1000, 128, 128, 50, 0.2f, 0.1f, 0.5f, 8);
#endif
        }
        {
            Actor *o = self->o;

#ifdef __mips__
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 7, 3, 1000, 0.2f, 128, 128, 50, 0.1f, 0.5f, 8);
#else
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 7, 3, 1000, 128, 128, 50, 0.2f, 0.1f, 0.5f, 8);
#endif
        }
    } else {
        {
            Actor *o = self->o;

#ifdef __mips__
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 16, 6, 1000, 0.2f, 128, 128, 50, 0.1f, 0.5f, 8);
#else
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 16, 6, 1000, 128, 128, 50, 0.2f, 0.1f, 0.5f, 8);
#endif
        }
        {
            Actor *o = self->o;

#ifdef __mips__
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 6, 2, 1000, 0.2f, 128, 128, 50, 0.1f, 0.5f, 8);
#else
            FUN_00122e68(o, FUN_001085f8(self->anim) + 15, 6, 2, 1000, 128, 128, 50, 0.2f, 0.1f, 0.5f, 8);
#endif
        }
    }
}
