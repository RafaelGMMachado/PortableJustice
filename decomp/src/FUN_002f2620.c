/* Pontos e direção da arena conforme o lado escolhido (nomes são hipóteses). */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern const f32 D_003F9C30[];   /* -0.0f */

typedef struct Self {
    char pad0[0x498];
    V3 pos;             /* 0x498 */
    char pad4A4[0x4D8 - 0x4A4];
    s32 who;            /* 0x4D8 */
    char pad4DC[0x51C - 0x4DC];
    V3 start;           /* 0x51C */
    V3 end;             /* 0x528 */
    V3 center;          /* 0x534 */
    V3 dir;             /* 0x540 */
} Self;

static inline void v3_ctor(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Os asm vazios só tiram do gcc 2.95 a base conhecida de pos (dependências do escalonador). */
void FUN_002f2620(Self *self)
{
    V3 t, o, o2;

    if (self->who == 0) {
        V3 *p = &o;
        V3 *p2 = &o2;
        V3 *pos;

        v3_ctor(p, 460.0f, -17.0f, 108.0f);
#ifdef __mips__
        asm("" : "=r"(pos) : "0"(&self->pos), "m"(o.x));
#else
        pos = &self->pos;
#endif
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        self->start = t;
        v3_ctor(p2, 492.0f, -17.0f, 108.0f);
        v3_ctor(&t, self->pos.x + o2.x, pos->y + o2.y, pos->z + o2.z);
        self->end = t;
        v3_ctor(p, 785.0f, -17.0f, 108.0f);
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        self->center = t;
        v3_ctor(&t, 0.0f, 1.0f, 0.0f);
        self->dir = t;
    } else if (self->who == 1) {
        f32 ny;
        V3 *p = &o;
        V3 *pos;

        v3_ctor(p, 13.0f, -465.0f, 108.0f);
#ifdef __mips__
        asm("" : "=r"(pos) : "0"(&self->pos), "r"(p), "r"(p), "m"(o.x));
#else
        pos = &self->pos;
#endif
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        self->start = t;
        v3_ctor(p, 13.0f, -497.0f, 108.0f);
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        self->end = t;
        v3_ctor(p, 13.0f, -790.0f, 108.0f);
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        ny = D_003F9C30[0];
        self->center = t;
        v3_ctor(&t, -1.0f, ny, 0.0f);
        self->dir = t;
    } else if (self->who == 2) {
        V3 *p = &o;
        V3 *pos;

#ifdef __mips__
        asm("" : "=r"(pos) : "0"(&self->pos), "r"(p), "r"(p));
#else
        pos = &self->pos;
#endif
        v3_ctor(p, -468.0f, 18.0f, 108.0f);
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        self->start = t;
        v3_ctor(p, -501.0f, 18.0f, 108.0f);
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        self->end = t;
        v3_ctor(p, -790.0f, 18.0f, 108.0f);
        v3_ctor(&t, self->pos.x + o.x, pos->y + o.y, pos->z + o.z);
        self->center = t;
        v3_ctor(&t, 0.0f, -1.0f, 0.0f);
        self->dir = t;
    }
}
