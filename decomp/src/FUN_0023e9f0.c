/* FUN_0023e9f0 (SpellMaceThrow): faz a maca sumir soltando particulas em cada osso do modelo. */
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

extern Mat34 FUN_0023ec70(MaceThrow *);
extern s32 FUN_00180d48(void *);
extern void FUN_00181338(void *, Mat34 *, s32, V3 *, f32, f32 *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern char D_006C67F8[];
extern V3 D_004D5838;

void FUN_0023e9f0(MaceThrow *self)
{
    s32 i;
    s32 n;

    { Mat34 m = FUN_0023ec70(self); self->mat = m; }
    self->fade += 1.0f / 30.0f;
    n = FUN_00180d48(self->model);
    {
        V3 pos;
        f32 w;

        v3_set(&pos, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < n; i++) {
            FUN_00181338(self->model, &self->mat, i, &pos, 1.0f, &w);
            particle_add(D_006C67F8, &pos, &D_004D5838, 0.0f);
        }
    }
    if (self->fade >= 1.0f) {
        Owner *o = self->o;
        VE *e = &o->vt[39];
        Owner *p = ((Owner *(*)(void *))e->f)((char *)o + e->d);
        VE *g = &p->vt[9];

        ((void (*)(void *, s32))g->f)((char *)p + g->d, 0);
        self->state = 3;
    }
}
