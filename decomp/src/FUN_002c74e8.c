/* Hypothesis: FUN_002c74e8(self) is a timed event: armed when the FUN_002ca018 distance is <= 180,
   it fires actions at frames 60, 180 and 210 and pushes the object up while its height is below 180. */
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Self {
    VEnt *vt;              /* 0x000 */
    char pad4[0x4B8 - 4];
    s32 time;              /* 0x4B8 */
    char pad4BC[0x40];
    s32 has4FC;            /* 0x4FC */
    s32 has500;            /* 0x500 */
    char pad504[8];
    s32 has50C;            /* 0x50C */
    s32 has510;            /* 0x510 */
    void *h514;            /* 0x514 */
    void *h518;            /* 0x518 */
    char pad51C[8];
    void *h524;            /* 0x524 */
    void *h528;            /* 0x528 */
    V3 v52C;               /* 0x52C */
    V3 v538;               /* 0x538 */
    char pad544[0x60];
    V3 v5A4;               /* 0x5A4 */
    V3 v5B0;               /* 0x5B0 */
    char pad5BC[8];
    s32 armed;             /* 0x5C4 */
} Self;

extern char D_003E6CD0[];
extern char D_003E6CF8[];
extern f32 FUN_002ca018(Self *, s32);
extern void FUN_002cae10(Self *, char *);
extern void FUN_002a4b10(void *, V3 *, s32);
extern void FUN_002c7660(Self *, V3 *);

static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Self *)o)->vt[n];

    return e->f((char *)o + e->d);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

void FUN_002c74e8(Self *self)
{
    if (self->armed == 0) {
        if (FUN_002ca018(self, 3) <= 180.0f) {
            self->time = 0;
            self->armed = 1;
        }
        if (self->armed == 0) {
            return;
        }
    }
    if (self->time == 60) {
        FUN_002cae10(self, D_003E6CD0);
    }
    if (self->time == 180) {
        FUN_002cae10(self, D_003E6CF8);
        if (self->time == 180) {
            if (self->has4FC != 0) {
                FUN_002a4b10(self->h514, &self->v538, 0);
            }
            if (self->has510 != 0) {
                FUN_002a4b10(self->h528, &self->v5B0, 0);
            }
        }
    }
    if (self->time == 210) {
        if (self->has500 != 0) {
            FUN_002a4b10(self->h518, &self->v52C, 0);
        }
        if (self->has50C != 0) {
            FUN_002a4b10(self->h524, &self->v5A4, 0);
        }
    }
    if (((V3 *)vcall(self, 1))->y < 180.0f) {
        V3 v;

        v3_set(&v, 0.0f, 1000.0f, 0.0f);
        FUN_002c7660(self, &v);
    }
}
