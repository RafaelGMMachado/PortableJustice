/* FUN_0023ef60: construtor de SpellNthDegree (base FUN_0019f2c8); inicia a animacao e cria o efeito. */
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

typedef struct NthDegree {
    SPELL_BASE;
    s32 tEnd;               /* 0x30 */
    s32 t1;                 /* 0x34 */
    void *anim;             /* 0x38 */
} NthDegree;

extern void Spell_construct(void *, s32, Owner *, s32, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 D_003F736C;

asm(".extern D_003F8FDC, 4");
asm(".extern D_003F8FE0, 4");
typedef struct Name { char *s; } Name;
extern Name D_003F8FDC;
extern Name D_003F8FE0;
extern char D_003BB3D0[];
extern s32 FUN_0013eec8(Owner *, char *, char *, f32, s32, s32, f32, s32);

NthDegree *SpellNthDegree_construct(NthDegree *self, s32 a1, s32 a2, s32 a3, Owner *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB3D0;
    self->tEnd = 0;
    self->t1 = 0;
    self->anim = 0;
    self->tEnd = D_003F736C + FUN_001f4ba0(o, D_003F8FDC.s, D_003F8FDC.s, 0, 0x802, &self->anim, 0.1f);
    self->t1 = FUN_00108660(self->anim, 3, 0.7f);
    FUN_0013eec8(self->o, *self->o->names, D_003F8FE0.s, 0.11f, 0, 0, 0.0f, 1);
    return self;
}
