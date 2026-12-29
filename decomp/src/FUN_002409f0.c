/* FUN_002409f0 (SpellWarcry): mantem o grito; no quadro 60 marca o fim e, solto o botao, encerra. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95: { delta, indice, funcao }. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 0x006];
    s32 pool;               /* 0x0A8 */
    s8 slot;                /* 0x0AC */
    char p0AD[0x260 - 0x0AD];
    char **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x6F8 - 0x3E0];
    char action[4];         /* 0x6F8 */
} Owner;

/* Parte comum das magias (construtor FUN_0019f2c8). */
#define SPELL_BASE \
    s32 x00; \
    u32 seed;               /* 0x04 */ \
    s32 level;              /* 0x08 */ \
    void *st;               /* 0x0C */ \
    Owner *o;               /* 0x10 */ \
    f32 x14;                /* 0x14 */ \
    s32 mode;               /* 0x18 */ \
    s32 x1C;                /* 0x1C */ \
    s32 x20;                /* 0x20 */ \
    s32 x24;                /* 0x24 */ \
    s32 end;                /* 0x28 */ \
    void *vt                /* 0x2C */

typedef struct Pose {
    s32 a;                  /* 0x00 */
    s32 b;                  /* 0x04 */
    Mat34 m;                /* 0x08 */
} Pose;

typedef struct Warcry {
    SPELL_BASE;
    Pose pose;              /* 0x30 */
    s32 state;              /* 0x68 */
    s32 tEnd;               /* 0x6C */
    s32 sound;              /* 0x70 */
    void *anim;             /* 0x74 */
    s32 frames;             /* 0x78 */
} Warcry;

extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 D_003F736C;

asm(".extern D_003F9004, 4");
asm(".extern D_003F8FFC, 4");
asm(".extern D_003F9014, 4");
extern char *D_003F9004;
extern char *D_003F8FFC;
extern char *D_003F9014;
extern void FUN_00240bc8(Warcry *);
extern void FUN_00240f10(Warcry *, s32);
extern s32 FUN_0019f428(Warcry *, s32);
extern s32 FUN_001d2628(void *);
extern s32 EffectFootShuffle_type(void);
extern void FUN_00137490(void *);

static inline Owner *comp_list(Owner *o)
{
    VE *e = &o->vt[42];

    return ((Owner *(*)(void *))e->f)((char *)o + e->d);
}

static inline void *comp_query(Owner *c)
{
    VE *e = &c->vt[4];
    char *p = (char *)c + e->d;

    return ((void *(*)(void *, s32))e->f)(p, EffectFootShuffle_type());
}

void FUN_002409f0(Warcry *self)
{
    FUN_00240bc8(self);
    FUN_00240f10(self, 0);
    if (++self->frames == 60) {
        self->end = D_003F736C;
    } else if (self->frames >= 60) {
        if (!FUN_0019f428(self, 0) || FUN_001d2628(self->o->action)) {
            void *x = comp_query(comp_list(self->o));

            if (x)
                FUN_00137490(x);
            FUN_001a43f8(lump_get_entry(*self->o->names, D_003F9014, 1), self->o, 1.0f);
            self->tEnd = D_003F736C + FUN_001f4ba0(self->o, D_003F9004, D_003F8FFC, 0, 0x802, &self->anim, 0.2f);
            self->state = 2;
        }
    }
}
