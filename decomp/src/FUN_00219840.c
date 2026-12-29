/* FUN_00219840 (TiaraProjectile): acrescenta ao rastro as duas pontas da tiara, de lado para a direcao do voo.
   Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x25C];
    void **names;           /* 0x260 */
} Actor;

typedef struct Node { char p00[0xC]; Actor *obj; } Node;
typedef struct Handle { Node *p; } Handle;

typedef struct Tiara {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[0x68];
    s32 maxLocks;           /* 0x78 */
    Handle hero;            /* 0x7C */
    V3 vel;                 /* 0x80 */
    f32 damage;             /* 0x8C */
    void *model;            /* 0x90 */
    void *tex;              /* 0x94 */
    Handle lock;            /* 0x98 */
    s32 trail;              /* 0x9C */
    s32 locks;              /* 0xA0 */
    s32 homing;             /* 0xA4 */
    s32 hit;                /* 0xA8 */
    s32 age;                /* 0xAC */
    s32 lostAt;             /* 0xB0 */
    s32 fB4;                /* 0xB4 */
    s32 sound;              /* 0xB8 */
    s16 angle;              /* 0xBC */
    s32 explodeAt;          /* 0xC0 */
    V3 fC4;                 /* 0xC4 */
    Handle last;            /* 0xD0 */
    s32 stuck;              /* 0xD4 */
} Tiara;

extern void FUN_0018e058(s32, BYREF(V3), BYREF(V3), f32);

static inline V3 *o_pos(void *p) { VE *e = &((Actor *)p)->vt[1]; return ((V3 *(*)(void *))e->f)((char *)p + e->d); }
static inline f32 o_radius(void *p) { VE *e = &((Actor *)p)->vt[5]; return ((f32 (*)(void *))e->f)((char *)p + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void FUN_00219840(Tiara *self, V3 *dir)
{
    V3 side;
    V3 a;
    V3 b;
    V3 *pa;
    f32 k = o_radius(self);

    v3_set(&a, dir->y, -dir->x, 0.0f);
    v3_mul(&side, &a, k);
    v3_add(&a, o_pos(self), &side);
    pa = &a;
    v3_sub(&b, o_pos(self), &side);
    FUN_0018e058(self->trail, BYREF_ARG(*pa), BYREF_ARG(b), 0.12f);
}
