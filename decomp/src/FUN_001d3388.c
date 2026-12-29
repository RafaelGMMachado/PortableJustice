#include "../include/function_names.h"
#include "../include/common.h"

/* Inicia o estado de ataque do personagem: escolhe a animação conforme a arma e dispara os efeitos. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct AnimRef {
    s32 f0;
    void *def;               /* 0x04 */
} AnimRef;

typedef struct Actor {
    VEnt *vt;                /* 0x000 */
    char pad004[0xC];
    u8 flags10;              /* 0x010 */
    char pad011[0x5B];
    s32 f6C;                 /* 0x06C */
    char pad070[0x38];
    s32 anim;                /* 0x0A8 */
    char pad0AC[0x1B4];
    AnimRef *anims;          /* 0x260 */
    char pad264[0x104];
    s32 id;                  /* 0x368 */
    char pad36C[0x70];
    s32 busy;                /* 0x3DC */
    char pad3E0[0x3A8];
    s32 state;               /* 0x788 */
} Actor;

typedef struct Def {
    s32 kind;
    char pad04[0xB4];
} Def;

typedef struct Self {
    Actor *actor;            /* 0x00 */
    s32 start;               /* 0x04 */
    s32 end;                 /* 0x08 */
    s32 f0C;
    s32 chained;             /* 0x10 */
    s32 f14, f18;
    s32 done;                /* 0x1C */
} Self;

extern Def D_006C2D60[];
typedef struct { s32 ticks; } Clock;
extern Clock D_003F736C;
extern f32 D_003F737C;
asm(".extern D_003F736C, 16");
asm(".extern D_003F737C, 16");

extern s32 FUN_001ca4f0(Actor *);
extern void FUN_00106a88(f32, void *, void *, s32);
#ifdef __mips__
extern void FUN_00122e68(Actor *, s32, s32, s32, s32, f32, s32, s32, s32, s32, f32, f32);
#else
extern void FUN_00122e68(Actor *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#endif
extern void FUN_00186828(Actor *, V3 *, s32, s32, s32, s32);
extern s32 FUN_001085f8(void *);

static inline s32 ne(s32 a, s32 b)
{
    return a != b;
}

static inline s32 busy_state(s32 st)
{
    s32 r = 0;

    if (ne(st, 8))
        r = st != 0x11;
    return r;
}

static inline void *vget(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void vset_int(void *o, s32 n, s32 v)
{
    VEnt *e = &((Obj *)o)->vt[n];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

static inline void vset_float(void *o, s32 n, f32 v)
{
    VEnt *e = &((Obj *)o)->vt[n];

    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline void v3_init(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void PlayerStateFalling_v1(Self *self)
{
    s32 n;
    s32 kind;

    self->actor->busy = 0;
    self->start = D_003F736C.ticks;
    if (FUN_001ca4f0(self->actor) == 1) {
        n = 0x1E;
    } else {
        n = FUN_001ca4f0(self->actor) == 4 ? 0x34 : 0x17;
    }
    kind = D_006C2D60[self->actor->id].kind;
    if (kind == 2) {
        if (busy_state(self->actor->state)) {
            self->actor->f6C = 0;
            if (vint(vget(self->actor, 39), 8) & 1) {
                self->actor->flags10 >>= 1;
            }
            vset_int(vget(self->actor, 39), 9, 0);
        }
        FUN_00106a88(0.17f, &self->actor->anim, self->actor->anims[n].def, 0x806);
    } else if (kind == 4) {
        if (self->chained == 0) {
            void *def = self->actor->anims[22].def;
            V3 vel;

            FUN_00106a88(0.1f, &self->actor->anim, def, 0x846);
#ifdef __mips__
            FUN_00122e68(self->actor, 0x14, 4, 6, 0x9C4, 0.25f, 0x40, 0xF, 0xF, 0x32, 10.0f, 10.0f);
#else
            FUN_00122e68(self->actor, 0x14, 4, 6, 0x9C4, 0x40, 0xF, 0xF, 0.25f, 10.0f, 10.0f, 0x32);
#endif
#ifdef __mips__
            FUN_00122e68(self->actor, 0x14, 5, 7, 0x9C4, 0.25f, 0x40, 0xF, 0xF, 0x32, 10.0f, 10.0f);
#else
            FUN_00122e68(self->actor, 0x14, 5, 7, 0x9C4, 0x40, 0xF, 0xF, 0.25f, 10.0f, 10.0f, 0x32);
#endif
#ifdef __mips__
            FUN_00122e68(self->actor, 0x14, 3, 2, 0xC8, 0.25f, 0x66, 0x66, 0, 0x32, 10.0f, 10.0f);
#else
            FUN_00122e68(self->actor, 0x14, 3, 2, 0xC8, 0x66, 0x66, 0, 0.25f, 10.0f, 10.0f, 0x32);
#endif
            vset_float(vget(self->actor, 35), 10, D_003F737C / 60.0f);
            v3_init(&vel, 0.0f, 0.0f, 1440.0f);
            FUN_00186828(self->actor, &vel, 0, 0, 0, 0);
            self->end = self->start + FUN_001085f8(def);
        } else {
            FUN_00106a88(0.383998007f, &self->actor->anim, self->actor->anims[n].def, 0x46);
        }
    } else {
        FUN_00106a88(0.383998007f, &self->actor->anim, self->actor->anims[n].def, 0x846);
    }
    self->done = 0;
    if (D_006C2D60[self->actor->id].kind != 4) {
        vset_float(vget(self->actor, 35), 10, -D_003F737C / 60.0f);
    }
}
