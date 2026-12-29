/* FUN_0018de00: pega o primeiro rastro livre (D_00657480, 64 vagas), preenche e devolve o id
 * (sequência << 8 | vaga); 0 se não houver vaga. */
#include "../include/common.h"

typedef struct Point {
    s16 x, y, z;    /* 0x00 */
    u16 time;       /* 0x06 */
} Point;

typedef struct Trail {
    Point pts[128]; /* 0x000 */
    s16 id;         /* 0x400 */
    u16 age;        /* 0x402 */
    u8 head;        /* 0x404 */
    u8 tail;        /* 0x405 */
    u8 type;        /* 0x406 */
    u8 width;       /* 0x407 */
    s16 life;       /* 0x408 */
    u8 r, g, b, a;  /* 0x40A */
    u8 pad40E;
    u8 kind;        /* 0x40F */
} Trail;

asm(".extern D_003F7EAC, 4");
extern Trail D_00657480[64];
extern s32 D_003F7EAC;

s32 FUN_0018de00(s32 type, s32 kind, f32 life, s32 width, s32 r, s32 g, s32 b, s32 a)
{
    s32 i;

    for (i = 0; i < 64; i++)
        if (D_00657480[i].id == 0)
            break;
    if (i == 64)
        return 0;
    {
        s32 n = D_003F7EAC;
        D_00657480[i].r = r;
        D_00657480[i].g = g;
        D_00657480[i].b = b;
        D_00657480[i].a = a;
        D_00657480[i].life = (s32)(life * 60.0f);
        D_00657480[i].width = width;
        D_00657480[i].kind = kind >> 2;
        D_00657480[i].type = type;
        D_00657480[i].head = 0;
        D_00657480[i].tail = 0;
        D_00657480[i].id = (n << 8) | i;
        D_00657480[i].age = 0;
        D_003F7EAC = n + 1;
        return D_00657480[i].id;
    }
}
