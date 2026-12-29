#include "../include/common.h"

typedef struct { u8 *cur; } Packet;
typedef struct { f32 m[6]; } Matrix;
typedef struct {
    /* 0x00 */ f32 x, y;
    char pad08[0x18];
} Vert;
typedef struct { Vert v[3]; } Tri;

extern Matrix D_006D18B8;
extern u8 *D_003FAA64;
extern u8 *D_003FAA68;
extern s32 D_003F7318;

static inline void addReg(Packet *p, u64 value, u64 reg)
{
    *(u64 *)p->cur = value;
    *(u64 *)(p->cur + 8) = reg;
    p->cur += 16;
}

static inline void addColor(Packet *p, u32 rgba)
{
    *(u32 *)p->cur = rgba;
    *(f32 *)(p->cur + 4) = 0.0f;
    *(u64 *)(p->cur + 8) = 1;
    p->cur += 16;
}

static inline void xform(const Matrix *m, const Vert *v, f32 *ox, f32 *oy)
{
    f32 x = v->x, y = v->y;

    *ox = m->m[4] + (x * m->m[0] + y * m->m[1]);
    *oy = m->m[5] + (x * m->m[2] + y * m->m[3]);
}

/* Desenha triângulos de uma cor com a matriz atual. */
void FUN_00330aa0(Packet *p, Tri *tris, s32 count, u64 color)
{
    s32 a, b, g, r, i, j;

    if (D_003F7318 - ((u64 *)D_003FAA68 - (u64 *)D_003FAA64) < 3000)
        return;
    a = (color >> 25) & 0x7F;
    b = (color >> 17) & 0x7F;
    g = (color & 0xFF00) >> 9;
    r = (color & 0xFF) >> 1;
    if (a < 0x7F) {
        addReg(p, 0x44, 0x42);
        addReg(p, 0x4B, 0);
        addReg(p, 0x31001, 0x47);
        addColor(p, r | (g << 8) | (b << 16) | (a << 24));
    } else {
        addReg(p, 3, 0);
        addColor(p, r | (g << 8) | (b << 16) | 0x80000000);
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            f32 px, py;

            xform(&D_006D18B8, &tris[i].v[j], &px, &py);
            addReg(p, (s64)(((s32)px << 5) + 0x8000) | ((s64)(((s32)py << 4) + 0x8000) << 16) | ((u64)0xC800 << 25), 5);
        }
    }
}
