/* FUN_00245898 (SpellBCMartial): cria os seis rastros dos ossos do dono, até o fim da magia. Nomes são
 * hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Hit { f32 time; u32 bone : 5; u32 b : 5; u32 c : 1; } Hit;

typedef struct SpellBCMartial {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x18];
    char *vt;               /* 0x2C */
    s32 end;                /* 0x30 */
    s32 ev;                 /* 0x34 */
    void *anim;             /* 0x38 */
    Hit hit[6];             /* 0x3C */
    s32 count;              /* 0x6C */
    s32 cur;                /* 0x70 */
    void *x74;              /* 0x74 */
    void *x78;              /* 0x78 */
} SpellBCMartial;

extern s32 D_003F736C;
extern void FUN_00122e68(Owner *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);

void FUN_00245898(SpellBCMartial *self)
{
    { Owner *o = self->o; FUN_00122e68(o, self->end - D_003F736C, 4, 0, 2500, 5, 5, 5, 0.25f, 1.0f, 1.0f, 200); }
    { Owner *o = self->o; FUN_00122e68(o, self->end - D_003F736C, 5, 1, 2500, 5, 5, 5, 0.25f, 1.0f, 1.0f, 200); }
    { Owner *o = self->o; FUN_00122e68(o, self->end - D_003F736C, 4, 6, 2500, 5, 5, 5, 0.25f, 1.0f, 1.0f, 200); }
    { Owner *o = self->o; FUN_00122e68(o, self->end - D_003F736C, 5, 7, 2500, 5, 5, 5, 0.25f, 1.0f, 1.0f, 200); }
    { Owner *o = self->o; FUN_00122e68(o, self->end - D_003F736C, 6, 2, 1250, 5, 5, 5, 0.25f, 1.0f, 1.0f, 200); }
    { Owner *o = self->o; FUN_00122e68(o, self->end - D_003F736C, 7, 3, 1250, 5, 5, 5, 0.25f, 1.0f, 1.0f, 200); }
}
