/* Procura os personagens dentro de um cone: a origem é a posição do ator mais um deslocamento, e o rumo é
 * o do deslocamento no plano. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor { VE *vt; } Actor;

typedef struct List { void *head; s32 p4, p8; } List;

extern char D_003D9DF0[];
extern s32 D_003F736C;

extern short FUN_00142d70(f32 y, f32 x);
extern f64 lib_fptodp(f32);
extern void debug_print(s32, char *, ...);
#ifdef __mips__
extern void FUN_00322300(V3, s32, f32, f32, s64, List *, f32, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif

static inline V3 *o_pos(Actor *o)
{
    return ((V3 *(*)(void *))o->vt[1].f)((char *)o + o->vt[1].d);
}

static inline void v3_inc(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void FUN_001f49c0(Actor *self, V3 *axis, V3 *side, V3 *side2, V3 *up, s64 mask, List *out, f32 range,
                  f32 angle)
{
    V3 p;
    V3 from;
    s32 yaw;
    f32 dy;
    f32 deg;

    p = *o_pos(self);
    v3_inc(&p, axis);
    dy = p.y - o_pos(self)->y;
    yaw = FUN_00142d70(dy, p.x - o_pos(self)->x);
    deg = (f32)yaw / 182.04445f;
    debug_print(0x800000, D_003D9DF0, lib_fptodp(range), lib_fptodp(deg), yaw,
                 lib_fptodp(angle), D_003F736C);
    from = *o_pos(self);
#ifdef __mips__
    FUN_00322300(from, yaw, range, angle, mask, out, 0.0f, 0, 1);
#else
    FUN_00322300(BYREF_ARG(from), yaw, mask, out, 0, 1, range, angle, 0.0f);
#endif
}
