/* FUN_0023df40 (SpellMaceThrow): prende a maca ao alvo, gira-a a cada quadro e a desenha. */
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

extern void *handle_target(void **);
extern s32 game_is_paused(void);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00141df8(Mat34 *, V3 *, s32);
extern void FUN_00141618(Mat34 *, Mat34 *, Mat34 *);
extern void gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s32, s32, s32);
extern void FUN_0017e9c8(s32);
extern void FUN_0017ea50(void);

static inline V3 *o_pos(void *p)
{
    Owner *o = p;
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void mat_clear(Mat34 *m)
{
    lib_memset(m, 0, 0x30);
}

static inline void mat_setpos(Mat34 *m, V3 *p)
{
    f32 x = p->x;
    f32 y = p->y;
    f32 z = p->z;

    m->m[9] = x;
    m->m[10] = y;
    m->m[11] = z;
}

void SpellMaceThrow_v5(MaceThrow *self)
{
    V3 pos;
    void **h = &self->target;

    if (*h) {
        pos = *o_pos(handle_target(h));
        self->mat.m[9] = pos.x;
        self->mat.m[10] = pos.y;
        self->mat.m[11] = pos.z;
        if (!game_is_paused()) {
            Mat34 m;
            V3 axis;
            V3 t;
            Mat34 *mp;

            mat_clear(&m);
            mp = &m;
            FUN_00140fb0(mp);
            v3_set(&axis, 1.0f, 0.0f, 1.0f);
            v3_norm(&t, &axis);
            FUN_00141df8(mp, &axis, -5000);
            FUN_00141618(&self->mat, mp, &self->mat);
        }
        gs_send_registers(self->model, self->tex, 1, &pos, &self->mat, 0, -1, 0, 0);
    }
    if (self->state == 2) {
        FUN_0017e9c8((s32)((1.0f - self->fade) * 127.0f));
        { V3 *p = &pos; v3_set(p, self->mat.m[9], self->mat.m[10], self->mat.m[11]); }
        gs_send_registers(self->model, self->tex, 1, &pos, &self->mat, 0, -1, 0, 0);
        FUN_0017ea50();
    }
}
