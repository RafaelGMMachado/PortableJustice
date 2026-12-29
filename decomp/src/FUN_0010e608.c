/* Passo de ida da transição de câmera: como a volta (FUN_0010e960), mas espera no destino e depois volta ou
   devolve o controle. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Pad {
    char pad0[0xC];
    u32 pressed; /* 0x0C */
} Pad;

typedef struct Camera {
    char pad0[0x118];
    s32 skippable;        /* 0x118 */
    s32 reverse;          /* 0x11C */
    s32 comeBack;         /* 0x120 */
    char pad124[4];
    f32 t;                /* 0x128 */
    f32 step;             /* 0x12C */
    f32 held;             /* 0x130 */
    f32 holdTime;         /* 0x134 */
    char pad138[4];
    s16 yaw0;             /* 0x13C */
    s16 pitch0;           /* 0x13E */
    s16 yaw1;             /* 0x140 */
    s16 pitch1;           /* 0x142 */
    s16 done;             /* 0x144 */
    char pad146[0x1A];
    V3 m1;                /* 0x160 */
    V3 m0;                /* 0x16C */
    V3 target;            /* 0x178 */
    V3 start;             /* 0x184 */
} Camera;

extern V3 D_006BC8F0;
extern s32 D_003FABCC;
extern s32 D_003FABE0[2];

extern void FUN_001411b8(f32 t, const V3 *p0, const V3 *p1, const V3 *m0, const V3 *m1, V3 *out);
extern f32 FUN_00141158(f32 t, f32 p0, f32 p1, f32 m0, f32 m1);
extern s16 FUN_001440e0(s32 a, s32 b, f32 t, f32 m0, f32 m1);
extern void FUN_00109db0(Camera *c, s32 v);
extern void FUN_00109db8(Camera *c, s32 v);
extern void effect_place_with_shake(Camera *c, V3 *dir, f32 x, f32 y, f32 z);
extern signed char player_pad_index(s32 i);
extern Pad *pad_input(s32 i);
extern void FUN_0018a0a8(void);
extern s32 FUN_0031c488(void);
extern s32 screen_width(void);
extern s32 FUN_0019c1c8(s32 v);
extern void rect_draw(s32 x, s32 y, s32 w, s32 h, s32 z, u32 rgba);
extern void FUN_00109c30(Camera *c);
extern void FUN_00109ca8(Camera *c, s32 a, s32 b);
extern void FUN_00147c78(s32 a);
extern void FUN_00117160(s32 a, s32 b);
extern void FUN_0010e960(Camera *c);
extern float fabsf(float);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_0010e608(Camera *c)
{
    V3 p;
    V3 d;
    f32 s;
    s32 i;
    s32 found;
    V3 *tg;

    if (c->reverse != 0) {
        FUN_0010e960(c);
        return;
    }
    v3_zero(&p);
    c->t += c->step;
    if (c->t > 1.0f)
        c->t = 1.0f;
    tg = &c->start;
    FUN_001411b8(c->t, &c->target, tg, &c->m1, &c->m0, &p);
    s = FUN_00141158(c->t, 0.0f, 1.0f, 0.0f, 0.0f);
    FUN_00109db0(c, FUN_001440e0(c->yaw1, c->yaw0, s, -1.0f, -1.0f));
    FUN_00109db8(c, FUN_001440e0(c->pitch1, c->pitch0, s, -1.0f, -1.0f));
    D_006BC8F0 = p;
    effect_place_with_shake(c, 0, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
    c->done = 0;
    v3_set(&d, D_006BC8F0.x - c->start.x, D_006BC8F0.y - tg->y, D_006BC8F0.z - tg->z);
    if (c->skippable != 0) {
        found = 0;
        for (i = 0; i < D_003FABCC; i++) {
            if (pad_input(player_pad_index(D_003FABE0[i]))->pressed & 0x800) {
                found = 1;
                FUN_0018a0a8();
            }
        }
        if (found) {
            c->done = -1;
            goto finish;
        }
    }
    if (fabsf(d.x) < 1.0f && fabsf(d.y) < 1.0f && fabsf(d.z) < 1.0f) {
        c->done = 1;
        c->held += EE_CONST(1.0f / 60.0f);
        if (c->held > c->holdTime) {
            if (c->comeBack == 0)
                goto finish;
            c->done = 0;
            c->reverse = 1;
            c->t = 0.0f;
            return;
        }
    }
    if (FUN_0031c488() < 0x2D0) {
        rect_draw(0, 0, screen_width(), FUN_0019c1c8(0x50), 7, 0x80000000);
        rect_draw(0, FUN_0031c488() - FUN_0019c1c8(0x50), screen_width(), FUN_0031c488(), 7, 0x80000000);
    }
    return;
finish:
    FUN_00109c30(c);
    FUN_00147c78(4);
    FUN_00117160(10, 0);
    FUN_00109ca8(c, 1, 0);
}
