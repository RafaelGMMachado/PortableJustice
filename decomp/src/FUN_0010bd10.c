/* Zoom da câmera: com a câmera automática, a distância segue o afastamento; senão o jogador troca de nível pelo
   analógico, com transição suave entre as distâncias. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7874, 4");

typedef struct Pad {
    char pad0[0xC];
    u32 pressed;          /* 0x0C */
    char pad10[0x14];
    f32 axis;             /* 0x24 */
} Pad;

typedef struct Camera {
    char pad0[0x40];
    s32 player;           /* 0x40 */
    char pad44[4];
    s32 force;            /* 0x48 */
    s32 locked;           /* 0x4C */
    s32 level;            /* 0x50 */
    s32 prevLevel;        /* 0x54 */
    s32 held;             /* 0x58 */
    s32 enabled;          /* 0x5C */
    char pad60[0x20];
    f32 blend;            /* 0x80 */
    f32 baseBlend;        /* 0x84 */
    char pad88[4];
    f32 speed;            /* 0x8C */
    f32 phase;            /* 0x90 */
    char pad94[0xC];
    f32 dist[6];          /* 0xA0 */
    f32 slow;             /* 0xB8 */
    char padBC[8];
    f32 spread;           /* 0xC4 */
    char padC8[0x28];
    s8 automatic;         /* 0xF0 */
    char padF1[0x33];
    f32 drag;             /* 0x124 */
    char pad128[0x27];
    s8 b14F;              /* 0x14F */
} Camera;

typedef struct Slot {
    s32 value;
    char pad[0x1C];
} Slot;

extern s32 D_003F7874;
extern u32 D_003FAD08[2];
extern Slot D_00575A38[2];
extern Slot D_00575A78[2];

extern Pad *pad_input(s32 i);
extern f32 FUN_00141158(f32 t, f32 p0, f32 p1, f32 m0, f32 m1);
extern void FUN_00145d00(s32 a);
extern s32 FUN_0010c100(Camera *c);
extern void FUN_00109dc0(Camera *c, f32 dist);
extern s32 FUN_001690a0(s32 player, s32 a);
extern float fabsf(float);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline void apply_blend(Camera *c)
{
    f32 from = c->dist[c->prevLevel];

    FUN_00109dc0(c, from + (c->dist[c->level] - from) * c->blend);
}

static inline void rumble(Camera *c)
{
    D_00575A38[c->player].value = 0x78;
    D_00575A78[c->player].value = FUN_001690a0(c->player, 0);
}

void FUN_0010bd10(Camera *c)
{
    s32 moved = 1;

    if (!(fabsf(pad_input(c->player)->axis) > 0.9f))
        moved = 0;
    if (c->automatic != 0) {
        f32 t;

        if (D_003F7874 != 0 && c->b14F == 0 && c->force == 0)
            return;
        c->level = 1;
        c->prevLevel = 2;
        {
            f32 k = fmax_(0.0f, c->spread - 0.1f);

            t = 1.0f - fmin_(1.0f, k + k);
        }
        if (c->force != 0 || c->b14F != 0)
            c->blend = t;
        else
            c->blend += (t - c->blend) * 0.05f;
        c->baseBlend = c->blend;
        apply_blend(c);
        if (moved)
            rumble(c);
    } else if (c->speed != 0.0f) {
        if (c->blend == 0.0f)
            FUN_00145d00(0x64);
        c->phase += (1.0f - c->drag * 0.5f) * c->speed;
        c->baseBlend = c->blend = FUN_00141158(c->phase, 0.0f, 1.0f, 0.5f, 0.5f);
        if (FUN_0010c100(c) != 0)
            c->speed = 0.0f;
        apply_blend(c);
    } else if (c->locked == 0 && c->enabled != 0 &&
               !(pad_input(c->player)->pressed & D_003FAD08[c->player])) {
        if (c->slow != 0.0f) {
            c->blend = c->baseBlend + (1.0f - c->baseBlend) * (1.0f - c->slow);
            apply_blend(c);
        }
        if (moved && c->held != 0) {
            if (c->level < 2 && pad_input(c->player)->axis > 0.9f) {
                s32 k = c->level;

                c->speed = 0.04f;
                c->blend = 0.0f;
                c->phase = 0.0f;
                c->prevLevel = k;
                c->level = k + 1;
            } else if (c->level != 0 && pad_input(c->player)->axis < -0.9f) {
                s32 k = c->level;

                c->blend = 0.0f;
                c->speed = 0.04f;
                c->phase = 0.0f;
                c->prevLevel = k;
                c->level = k - 1;
            } else {
                rumble(c);
            }
        }
    }
    c->held = !moved;
}
