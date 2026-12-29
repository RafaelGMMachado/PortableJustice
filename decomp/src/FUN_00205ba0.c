#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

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

extern char D_003B9340[];
extern void FUN_002063c0(Bat *, s32);
extern void list_free_all(void *);
extern void FUN_00108510(Track *, s32);
extern void StandardModel_destroy(void *, s32);
extern void GameObject_destroy(BatFlock *, s32);
extern void FUN_0017b3b0(BatFlock *);

/* BatFlock::~BatFlock: destroi os morcegos, solta o dono e desfaz animacoes e desenho. */
void BatFlock_destroy(BatFlock *self, s32 flags)
{
    s32 i;

    self->vt = D_003B9340;
    for (i = 0; i < 50; i++) {
        if (self->bat[i])
            FUN_002063c0(self->bat[i], 3);
        self->bat[i] = 0;
    }
    list_free_all(&self->owner);
    {
        Track *t = self->track;

        if (t) {
            Track *e = t + 3;

            while (t != e) {
                e--;
                FUN_00108510(e, 0);
            }
        }
    }
    StandardModel_destroy(self->draw, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
