/* FUN_00246928: construtor de SpellBCScream (base FUN_0019f2c8); zera a pose e inicia a animacao. */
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

typedef struct Scream {
    SPELL_BASE;
    Pose pose;              /* 0x30 */
    s32 state;              /* 0x68 */
    s32 tEnd;               /* 0x6C */
    s32 sound;              /* 0x70 */
    void *anim;             /* 0x74 */
    s32 frames;             /* 0x78 */
} Scream;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

extern void Spell_construct(void *, s32, Owner *, s32, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 D_003F736C;

asm(".extern D_003F90D0, 4");
asm(".extern D_003F90C8, 4");
typedef struct Name { char *s; } Name;
extern Name D_003F90D0;
extern Name D_003F90C8;
extern char D_003BB928[];
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Pose *, V3 *, V3 *);

static inline void pose_init(Pose *p)
{
    V3 a;
    V3 b;

    p->a = 0;
    p->b = 0;
    lib_memset(&p->m, 0, 0x30);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(p, &a, &b);
}

Scream *SpellBCScream_construct(Scream *self, s32 a1, s32 a2, s32 a3, Owner *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB928;
    pose_init(&self->pose);
    self->state = 0;
    self->tEnd = 0;
    self->sound = -1;
    self->anim = 0;
    self->tEnd = D_003F736C + FUN_001f4ba0(o, D_003F90D0.s, D_003F90C8.s, 1, 0x802, &self->anim, 0.1f);
    self->mode = 4;
    self->frames = 0;
    return self;
}
