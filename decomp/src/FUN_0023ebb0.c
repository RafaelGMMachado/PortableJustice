/* FUN_0023ebb0 (SpellMaceThrow): le dois pontos do modelo da maca e alimenta o rastro. */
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

extern void FUN_0017e1f0(void *, void *, s32, V3 *, V3 *);
extern void FUN_00142640(V3 *, Mat34 *, V3 *);
extern void FUN_0018e058(s32, V3 *, V3 *, f32);

void FUN_0023ebb0(MaceThrow *self)
{
    V3 a;
    V3 b;

    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    FUN_0017e1f0(self->model, 0, 0, &a, 0);
    FUN_0017e1f0(self->model, 0, 1, &b, 0);
    FUN_00142640(&a, &self->mat, &a);
    FUN_00142640(&b, &self->mat, &b);
    FUN_0018e058(self->trail, &a, &b, 0.15f);
}
