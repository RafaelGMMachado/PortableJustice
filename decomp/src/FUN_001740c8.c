/* Pacote VIF de luzes com só a cor ambiente dada. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pkt { u8 *p; } Pkt;
typedef struct Q16 { s16 x, y, z, w; } Q16;

static inline void put(Pkt *k, u32 v) { *(*(u32 **)&k->p)++ = v; }

void light_packet_ambient(Pkt *k, s32 v)
{
    f32 (*m)[4];
    Q16 *c;
    s32 i;

    put(k, 0x6D048000);
    c = (Q16 *)k->p;
    k->p += 0x20;
    put(k, 0x1400000E);
    put(k, 0x6C06C000);
    m = (f32 (*)[4])k->p;
    k->p += 0x60;
    put(k, 0x14000004);
    c[0].x = v;
    c[0].y = v;
    c[0].z = v;
    c[0].w = 0;
    m[0][0] = 1.0f;
    m[1][0] = 0.0f;
    m[2][0] = 0.0f;
    m[3][0] = 0.0f;
    m[4][0] = 1e21f;
    m[5][0] = -1.0f;
    for (i = 1; i < 4; i++) {
        c[i].x = 0;
        c[i].y = 0;
        c[i].z = 0;
        c[i].w = 0;
        m[0][i] = 1.0f;
        m[1][i] = 0.0f;
        m[2][i] = 0.0f;
        m[3][i] = 0.0f;
        m[4][i] = 0.0f;
        m[5][i] = 0.0f;
    }
}
