/* FUN_0023dd88: construtor de SpellMaceThrow (base FUN_0019f2c8); carrega modelo, textura e som da maca. */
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

typedef struct MaceThrow {
    SPELL_BASE;
    s32 state;              /* 0x30 */
    s32 tThrow;             /* 0x34 */
    s32 tHit;               /* 0x38 */
    void *anim;             /* 0x3C */
    void *model;            /* 0x40 */
    void *tex;              /* 0x44 */
    void *target;           /* 0x48: handle */
    Mat34 mat;              /* 0x4C (translacao em 0x70) */
    f32 fade;               /* 0x7C */
    s32 trail;              /* 0x80 */
    s32 sound;              /* 0x84 */
    f32 aim;                /* 0x88: componente z da mira */
} MaceThrow;

extern void Spell_construct(void *, s32, Owner *, s32, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 D_003F736C;

asm(".extern D_003F8FD0, 4");
asm(".extern D_003F8FD4, 4");
asm(".extern D_003F8FD8, 4");
typedef struct Name { char *s; } Name;
extern Name D_003F8FD0;
extern Name D_003F8FD4;
extern Name D_003F8FD8;
extern char D_003BB338[];
extern char D_003DF9C0[];
extern char D_003DF9D0[];
extern void handle_set(void **, void *);
extern void *lib_memset(void *, s32, s32);

static inline void h_init(void **h)
{
    *h = 0;
    handle_set(h, 0);
}

MaceThrow *SpellMaceThrow_construct(MaceThrow *self, s32 a1, s32 a2, s32 a3, Owner *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003BB338;
    self->state = 0;
    self->tThrow = 0;
    self->tHit = 0;
    self->anim = 0;
    self->model = 0;
    self->tex = 0;
    h_init(&self->target);
    lib_memset(&self->mat, 0, 0x30);
    self->fade = 0.0f;
    self->trail = -1;
    self->sound = -1;
    self->tThrow = D_003F736C + FUN_001f4ba0(o, D_003F8FD4.s, D_003F8FD0.s, 0, 0x802, &self->anim, 0.1f);
    self->tHit = FUN_00108660(self->anim, 3, 0.45f);
    self->model = lump_get_entry(*o->names, D_003DF9C0, 1);
    self->tex = lump_get_entry(*o->names, D_003DF9D0, 1);
    self->sound = FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8FD8.s, 1), self->o, 1.0f);
    self->aim = 0.0f;
    return self;
}
