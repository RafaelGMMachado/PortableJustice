/* FUN_002fad78: escolha do proximo golpe de um chefe pela distancia aos jogadores
 * (nomes sao hipoteses). Devolve 1 quando o alvo saiu do alcance. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Dists { f32 v[2]; } Dists;

typedef struct Obj Obj;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct Step {
    s8 busy;                    /* 0x58 */
    s8 step;                    /* 0x59 */
} Step;

struct Obj {
    VE *vtable;                 /* 0x000 */
    char p4[0x58 - 4];
    Step state;                 /* 0x058 */
    char p5A[0x60 - 0x5A];
    char path[0xB4 - 0x60];     /* 0x060 */
    char anim[0x140 - 0xB4];    /* 0x0B4 */
    char fx[0x254 - 0x140];     /* 0x140 */
    s32 mode;                   /* 0x254 */
    char p258[0x280 - 0x258];
    s32 stunned;                /* 0x280 */
    char p284[0x4B8 - 0x284];
    char shot[0x4E0 - 0x4B8];   /* 0x4B8 */
    s32 level;                  /* 0x4E0 */
    char p4E4[0x500 - 0x4E4];
    s32 queued;                 /* 0x500 */
    s32 target;                 /* 0x504 */
    s32 hits;                   /* 0x508 */
    s32 used;                   /* 0x50C */
};

typedef struct Player {
    char p0[0x6C];
    Obj *entity;                /* 0x6C */
    char p70[0xB8 - 0x70];
} Player;

extern Player D_006C2D60[2];
extern s32 D_003F85F8;          /* numero de jogadores */
extern s32 D_003F7604;
extern s32 D_003A9F30[];
extern Dists D_003F9C78[];

extern s32 FUN_002fcb20(void *path);
extern Obj *handle_target(s32 *handle);
extern f32 FUN_00188c88(Obj *obj);
extern void FUN_002fb410(Obj *self, s32 v);
extern void FUN_002fb468(Obj *self);
extern void StandardTarget_v5(void *shot, Obj *target);
extern void FUN_002fe008(void *fx, s32 v);
extern s32 FUN_002fe240(void);
extern void FUN_002fccc8(void *anim, s32 v);
extern f32 sqrtf(f32);

#define VCALL(o, n, type) ((type)(o)->vtable[n].fn)
#define VSELF(o, n) ((Obj *)((char *)(o) + (o)->vtable[n].delta))

static inline V3 *get_pos(Obj *o)
{
    return VCALL(o, 1, V3 *(*)(Obj *))(VSELF(o, 1));
}

static inline f32 get_reach(Obj *o)
{
    return VCALL(o, 5, f32 (*)(Obj *))(VSELF(o, 5));
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 flat_dist(Obj *a, Obj *b)
{
    V3 d;
    V3 *pa = get_pos(a);
    V3 *pb = get_pos(b);

    v3_sub(&d, pa, pb);
    return sqrtf(d.x * d.x + d.y * d.y) - 36.0f;
}

static inline f32 target_dist(Obj *self)
{
    V3 d;
    V3 *a = get_pos(self);
    V3 *b = get_pos(handle_target(&self->target));

    v3_sub(&d, a, b);
    return sqrtf(d.x * d.x + d.y * d.y) - 36.0f;
}

static inline void play(Obj *self, s32 anim)
{
    FUN_002fccc8(self->anim, anim);
    self->state.step = 2;
}

s32 FUN_002fad78(Obj *self)
{
    Step *st = &self->state;

    if (st->busy == 0) {
        if (st->step != -1 || self->queued != -1 || self->stunned != 0 || !FUN_002fcb20(self->path))
            return 0;
        if (self->target != 0) {
            f32 dist;
            f32 limit;

            dist = target_dist(self);
            {
                Dists dists = D_003F9C78[0];
                s32 i;

                for (i = 0; i < D_003F85F8; i++) {
                    if (D_006C2D60[i].entity != 0) {
                        dists.v[i] = flat_dist(D_006C2D60[i].entity, self);
                    }
                }
                if (dists.v[0] < 24.0f && dists.v[1] < 24.0f && FUN_00188c88(self) < 0.6f) {
                    self->mode = 4;
                    FUN_002fb410(self, 4);
                    return 0;
                }
            }
            if (dist < get_reach(self)) {
                self->mode = 0;
                FUN_002fb410(self, 4);
                return 1;
            }
            if (120.0f < dist && FUN_00188c88(self) < 0.45f) {
                void *shot;

                self->mode = 3;
                FUN_002fb410(self, 4);
                shot = self->shot;
                FUN_002fb468(self);
                StandardTarget_v5(shot, handle_target(&self->target));
                FUN_002fe008(self->fx, 1);
                st->step = 3;
            } else if ((self->hits != 0
                        && !(self->level == 2 && self->used == 0
                             && FUN_002fe240() < D_003A9F30[D_003F7604 - 1]))
                       || (limit = 0.5f, limit < FUN_00188c88(self))) {
                self->mode = FUN_00188c88(self) < 0.5f ? 1 : 2;
                FUN_002fb410(self, 4);
            } else {
                switch (self->level) {
                case 0:
                    FUN_002fccc8(self->anim, 3);
                    break;
                case 1:
                    FUN_002fccc8(self->anim, 2);
                    break;
                default: {
                    f32 r = FUN_00188c88(self);

                    if (self->hits == 0 && r < 0.333f)
                        FUN_002fccc8(self->anim, 3);
                    else if (self->used != 0 && r < limit)
                        FUN_002fccc8(self->anim, 3);
                    else if (FUN_002fe240() > D_003A9F30[D_003F7604 - 1] - 3)
                        FUN_002fccc8(self->anim, 3);
                    else if (self->hits == 0 && r < 0.6666f)
                        FUN_002fccc8(self->anim, 2);
                    else if (self->used != 0)
                        FUN_002fccc8(self->anim, 2);
                    else
                        FUN_002fccc8(self->anim, 1);
                    break;
                }
                }
                st->step = 2;
            }
        }
    }
    return 0;
}
