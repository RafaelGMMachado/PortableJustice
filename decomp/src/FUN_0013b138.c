/* FUN_0013b138 (EffectLassoCapture): monta 16 pontos em volta de cada alvo e entrega a corda.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

/* no da corda e corda */
typedef struct Node { V3 pos; V3 vel; } Node;

typedef struct Rope {
    s32 count;
    char p04[0x10];
    Node *node;             /* 0x14 */
} Rope;

typedef struct Timer { s32 last; f32 t; } Timer;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x49C];
    Rope *rope;             /* 0x4A0 */
    char p4A4[0x2E0];
    s32 action;             /* 0x784 */
} Actor;

/* EffectLassoCapture (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 f0C;                /* 0x0C */
    s32 kind;               /* 0x10 */
    Timer time;             /* 0x14 */
    f32 radius;             /* 0x1C */
    Rope *rope;             /* 0x20 */
    Actor *hero;            /* 0x24 */
    s32 count;              /* 0x28 */
    s32 sound;              /* 0x2C */
    Handle target[11];      /* 0x30 */
    f32 scale;              /* 0x5C */
    s32 max;                /* 0x60 */
} Self;

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
extern void *handle_target(void *);
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
extern void FUN_001977e8(void *, s32, void *, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00197358(void *, void *, f32);

typedef struct Pose { f32 v[12]; } Pose;

static inline void pose_clear(Pose *p) { lib_memset(p, 0, 0x30); }

static inline void rope_step(void *rope, Pose *p, f32 dt) { FUN_00197358(rope, p, dt); }

extern void FUN_00189640(Actor *, s32, s32, V3 *, s32, f32);

void EffectLassoCapture_v1(Self *self)
{
    if (self->rope && self->count) {
        V3 pts[160];
        Pose pose;
        V3 *p = pts;
        s32 n = 159;
        s32 i;

        do {
            v3_zero(p);
            p++;
            n--;
        } while (n != -1);
        for (i = 0; i < self->count; i++)
            FUN_00189640(handle_target(&self->target[i]), 4, 5, &pts[i * 16], 16, 0.0f);
        FUN_001977e8(self->rope, 5, pts, self->count * 16);
        pose_clear(&pose);
        rope_step(self->rope, &pose, 0.016666668f);
        FUN_001977e8(self->rope, 0, 0, 0);
    }
}
