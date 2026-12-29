/* FUN_00319fe8: monta as matrizes da malha, guarda a atual como anterior e percorre os
 * vertices com os microprogramas 0x320 e 0x420 da VU0. Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_vu0.h"

typedef struct Mtx { f32 m[12]; } Mtx;
typedef struct Vtx { u8 b[0x30]; } Vtx;
typedef struct Obj {
    char pad0[0x300];
    Mtx cur;        /* 0x300 */
    Mtx prev;       /* 0x330 */
    char pad360[0x3C];
    Vtx *vtx;       /* 0x39C */
    char pad3A0[8];
    u32 cols;       /* 0x3A8 */
    u32 rows;       /* 0x3AC */
    char pad3B0[0x10];
    f32 sx;         /* 0x3C0 */
    f32 sy;         /* 0x3C4 */
} Obj;

extern void *FUN_00374bec(void *, s32, s32);
extern void FUN_00142708(Mtx *, Mtx *);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_0039ed98(Mtx *, f32, f32, f32, f32);
extern void FUN_0039ee68(Vtx *, Vtx *);
extern void FUN_0039ee80(Vtx *, Vtx *);
extern void FUN_0039ee98(Vtx *, Vtx *);
extern void FUN_0039eeb0(Vtx *, Vtx *);

static inline void clear(Mtx *x) {
    FUN_00374bec(x, 0, sizeof(Mtx));
}

#ifdef __mips__
/* canal DMA 0 (VIF0): espera a transferencia terminar */
#define WAIT_DMA() \
    while (*(volatile u32 *)(__PTRDIFF_TYPE__)0x10008000 & 0x100) { }
#define CALLMS(a) asm volatile("vcallms " #a)
#define SYNC() asm volatile("qmtc2.i $0,$vf0")
#else
#define WAIT_DMA()
#define CALLMS(a) vu0_start(a)
#define SYNC()
#endif

void FUN_00319fe8(Obj *self, f32 a, f32 b, f32 c) {
    Mtx m;
    Mtx out;
    Vtx *p;
    Vtx *q;
    u32 i;
    f32 inv = 1.0f - c;
    Mtx *po;

    clear(&m);
    FUN_00142708(&m, &self->cur);
    clear(&out);
    FUN_00141618(&out, &self->prev, &m);
    self->prev = self->cur;
    FUN_0039ed98(&out, self->sy * a / b, self->sx * a, inv, c);

    p = self->vtx;
    FUN_0039ee68(p, p + 1);
    q = p + 2;
    WAIT_DMA();
    CALLMS(0x320);
    for (i = 0; i < self->rows * self->cols - 4; i += 4) {
        FUN_0039ee80(q, q + 1);
        q += 2;
        CALLMS(0x420);
        FUN_0039ee98(p, p + 1);
        p += 2;
        FUN_0039ee68(q, q + 1);
        q += 2;
        CALLMS(0x320);
        FUN_0039eeb0(p, p + 1);
        p += 2;
    }
    FUN_0039ee80(q, q + 1);
    CALLMS(0x420);
    FUN_0039ee98(p, p + 1);
    p += 2;
    SYNC();
    FUN_0039eeb0(p, p + 1);
}
