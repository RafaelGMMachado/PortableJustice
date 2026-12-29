/* FUN_00239a00: construtor de SpellGeyser (base FUN_0019f2c8); inicia a animacao e o som. */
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

typedef struct Geyser {
    SPELL_BASE;
    s32 x30;                /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 t1;                 /* 0x38 */
    s32 t2;                 /* 0x3C */
    s32 count;              /* 0x40 */
    s32 x44;                /* 0x44 */
    void *anim;             /* 0x48 */
} Geyser;

extern void Spell_construct(void *, s32, Owner *, s32, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 D_003F736C;

asm(".extern D_003F8F88, 4");
asm(".extern D_003F8F8C, 4");
typedef struct Name { char *s; } Name;
extern Name D_003F8F88;
extern Name D_003F8F8C;
extern char D_003BB0D8[];

Geyser *SpellGeyser_construct(Geyser *self, s32 a1, s32 a2, s32 a3, Owner *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB0D8;
    self->x30 = 0;
    self->tEnd = 0;
    self->t1 = 0;
    self->t2 = 0;
    self->count = 0x28;
    self->x44 = 0;
    self->anim = 0;
    self->tEnd = D_003F736C + FUN_001f4ba0(o, D_003F8F88.s, D_003F8F88.s, 1, 0x802, &self->anim, 0.02f);
    self->t1 = FUN_00108660(self->anim, 3, 1.0333333f);
    self->t2 = FUN_00108660(self->anim, 3, 0.73333335f);
    self->mode = 0;
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8F8C.s, 1), self->o, 1.0f);
    return self;
}
