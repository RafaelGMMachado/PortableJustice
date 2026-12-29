/* Pacote VIF de luzes: cor ambiente dos globais e três luzes direcionais zeradas. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct Pkt { u8 *p; } Pkt;
typedef struct Q16 { s16 x, y, z, w; } Q16;
typedef struct Luz { s32 m[3][4]; u32 a, b; Q16 c[5]; } Luz;

extern struct { s16 v; } D_003FADB8, D_003FADBA, D_003FADBC, D_003FADBE;

static inline void put(Pkt *k, u32 v) { *(*(u32 **)&k->p)++ = v; }
static inline void put16(Pkt *k, s16 v) { *(*(s16 **)&k->p)++ = v; }

static inline void zera(Luz *l)
{
    s32 i;
    Q16 *c = &l->c[0];
    s32 (*m)[4] = l->m;

    for (i = 0; i < 4; i++) {
        c[i].x = 0;
        c[i].y = 0;
        c[i].z = 0;
        c[i].w = 0;
        m[0][i] = 0;
        m[1][i] = 0;
        m[2][i] = 0;
    }
}

void FUN_00173cb0(Pkt *k)
{
    Luz *l;

    put(k, 0x6C03C000);
    l = (Luz *)k->p;
    k->p += 0x30;
    put(k, 0x14000010);
    put(k, 0x6D058000);
    k->p += 0x20;
    put16(k, D_003FADB8.v);
    put16(k, D_003FADBA.v);
    put16(k, D_003FADBC.v);
    put16(k, D_003FADBE.v);
    put(k, 0x14000024);
    zera(l);
}
