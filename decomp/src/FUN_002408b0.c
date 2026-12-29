/* FUN_002408b0 (SpellWarcry): no fim da preparacao inicia a animacao do grito, o efeito e os sons. */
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

#ifdef __mips__
extern s32 FUN_001f4ba0(Owner *, f32, char *, char *, s32, s32, void **);
#else
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
#endif
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 D_003F736C;

asm(".extern D_003F9004, 4");
asm(".extern D_003F8FFC, 4");
asm(".extern D_003F9008, 4");
asm(".extern D_003F900C, 4");
asm(".extern D_003F9010, 4");
extern char *D_003F9004;
extern char *D_003F8FFC;
extern char *D_003F9008;
extern char *D_003F900C;
extern char *D_003F9010;
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_00137280(Owner *, s32, s32, f32);
extern void FUN_001a36b8(s32);
extern void FUN_00240f10(Warcry *, s32);

void FUN_002408b0(Warcry *self)
{
    if (self->tEnd - 1 == D_003F736C) {
#ifdef __mips__
        FUN_001f4ba0(self->o, 0.1f, D_003F9004, D_003F8FFC, 1, 0x803, &self->anim);
#else
        FUN_001f4ba0(self->o, D_003F9004, D_003F8FFC, 1, 0x803, &self->anim, 0.1f);
#endif
        if (self->o->f3DC == 0) {
            void *r = lump_get_entry(*self->o->names, D_003F9008, 1);

            FUN_00106a88(0.1f, &self->o->pool, r, 0x3801);
            FUN_00137280(self->o, self->o->slot - 2, 0, 0.01f);
        }
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F900C, 1), self->o, 1.0f);
        self->sound = FUN_001a43f8(lump_get_entry(*self->o->names, D_003F9010, 1), self->o, 1.0f);
        FUN_001a36b8(self->sound);
        FUN_00240f10(self, 1);
        self->state = 1;
    }
}
