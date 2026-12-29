#include "../include/function_names.h"
#include "../include/common.h"

/* Inicializa as superficies de agua: lista encadeada e cabecalhos VIF de cada linha. Nomes sao hipoteses. */
asm(".extern D_003F853C, 4");
asm(".extern D_003F8544, 4");
asm(".extern D_003FB170, 4");

typedef struct Row {
    u32 vif[4];
    s16 a[32];
} Row;                      /* 0x50 */

typedef struct Water {
    u8 pad0[0x40];
    Row rows[33];           /* 0x40 */
    u8 padA90[0x804];
    s32 time;               /* 0x1294 */
    struct Water *next;     /* 0x1298 */
    struct Water *prev;     /* 0x129C */
    u8 pad12A0[0x10];
} Water;                    /* 0x12B0 */

extern struct { s32 n; } D_003F853C;
extern struct { Water *w; } D_003F8544;
extern Water *D_003FB16C;
extern Water *D_003FB170;

extern void *lib_memset(void *, s32, s32);

typedef struct Pkt { u32 *p; s32 pad[2]; } Pkt;

static inline void init(Pkt *p, u32 *q)
{
    p->p = q;
}

static inline void put(Pkt *p, u32 v)
{
    *p->p++ = v;
}

static inline u32 unpack(u32 fmt, u32 m, u32 num, u32 imm)
{
    return imm | (num << 16) | (m << 24) | fmt;
}

void FUN_001b8720(void)
{
    s32 i;
    s32 j;

    lib_memset(D_003F8544.w, 0, D_003F853C.n * sizeof(Water));
    D_003FB16C = D_003F8544.w;
    D_003F8544.w[0].next = &D_003F8544.w[1];
    for (i = 1; i < D_003F853C.n - 1; i++) {
        D_003F8544.w[i].next = &D_003F8544.w[i + 1];
        D_003F8544.w[i].prev = &D_003F8544.w[i - 1];
    }
    D_003F8544.w[i].prev = &D_003F8544.w[i - 1];
    D_003FB170 = &D_003F8544.w[i];
    for (i = 0; i < D_003F853C.n; i++) {
        D_003F8544.w[i].time = -100000;
    }
    for (i = 0; i < D_003F853C.n; i++) {
        for (j = 0; j < 33; j++) {
            Pkt p;

            init(&p, D_003F8544.w[i].rows[j].vif);

            if (j == 0)
                put(&p, 0);
            else
                put(&p, 0x14000038);
            put(&p, 0);
            if (j == 32) {
                put(&p, 0);
                put(&p, 0);
            } else {
                s32 dst = (j + 1) % 3 * 300;

                put(&p, dst | 0x4000000);
                put(&p, unpack(0x60000000, 1, 32, dst));
            }
        }
    }
}
