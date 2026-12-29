#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Bat {
    V3 pos;             /* 0x00 */
    V3 vel;             /* 0x0C */
    f32 speed;          /* 0x18 */
    f32 dist;           /* 0x1C: distancia ate o vizinho */
    s32 state;          /* 0x20 */
    s32 timer;          /* 0x24 */
    struct Bat *near;   /* 0x28: vizinho mais proximo */
} Bat;

typedef struct Key {
    void *res;
    s32 b;
    f32 f8;
    s32 fC;
    f32 f10;
    char p14[8];
    s16 flags;
    s16 p1E;
} Key;

typedef struct Track {
    s32 f0;
    u8 count;
    u8 f5;
    Key keys[1];        /* 0x08 */
} Track;

typedef struct BatFlock {
    void *vt;           /* 0x000 */
    char p4[0x54];
    f32 maxSpeed;       /* 0x058 */
    f32 minPct;         /* 0x05C */
    f32 maxPct;         /* 0x060 */
    f32 maxAccel;       /* 0x064 */
    f32 cruise;         /* 0x068 */
    f32 sepDist;        /* 0x06C */
    f32 sight;          /* 0x070 */
    s32 hops;           /* 0x074 */
    char draw[0x30];    /* 0x078 */
    Track track[3];     /* 0x0A8 */
    void *owner;        /* 0x120: handle */
    Bat *bat[50];       /* 0x124 */
    s32 max;            /* 0x1EC */
    s32 n;              /* 0x1F0 */
    V3 home;            /* 0x1F4 */
    s32 time;           /* 0x200 */
    V3 target;          /* 0x204 */
    V3 dir;             /* 0x210 */
} BatFlock;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline s64 vlong(void *o, s32 off) { VE *e = VENT(o, off); return ((s64 (*)(void *))e->f)((char *)o + e->d); }
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }

typedef struct Mat34 { f32 m[12]; } Mat34;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00143180(Mat34 *, V3 *, V3 *, f32);
#ifdef __mips__
extern s32 gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s64, s32, s32);
#else
extern s32 gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, int, s32, s32);
#endif

static inline void v3_neg(V3 *r, V3 *a)
{
    f32 x = -a->x, y = -a->y, z = -a->z;

    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* Desenha cada morcego do bando, alternando entre as 3 animacoes. */
void BatFlock_v24(BatFlock *self)
{
    Mat34 m;
    V3 p;
    V3 d;
    s32 i;
    s32 k = 0;

    lib_memset(&m, 0, sizeof(m));
    for (i = 0; i < self->n; i++) {
        p = self->bat[i]->pos;
        v3_neg(&d, &self->bat[i]->vel);
        FUN_00143180(&m, &p, &d, 1.1f);
        {
            void *model = vptr(vptr(self, 0x138), 0x10);
            void *tex = vptr(vptr(self, 0x138), 0x20);

            v3_zero(&p);
            gs_send_registers(model, tex, 0, &p, &m, &self->track[k], vlong(vptr(self, 0x138), 0x30), 0, 0);
        }
        k++;
        if (k >= 3)
            k = 0;
    }
}
