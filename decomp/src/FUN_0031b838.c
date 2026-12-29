#include "../include/function_names.h"
#include "../include/common.h"

/* Vertices de 0x30 bytes processados em pares na VU0 (hipotese: fita/malha). */
typedef struct Vtx { s32 q[12]; } Vtx;
typedef struct Self {
    char pad0[0x390];
    s32 m390[6];
    s32 count;
} Self;

extern s32 D_003F9E98;
asm(".extern D_003F9E98, 4");

extern void vu0_begin_strip(void *m, Vtx *a, Vtx *b, Vtx *c);
extern void FUN_0039ef40(Vtx *a0, Vtx *a1, Vtx *a2, Vtx *a3, Vtx *t0, Vtx *t1);
extern void vu0_run_strip_buffer(void);
extern void vu0_read_strip_vertices(Vtx *a0, Vtx *a1);

void FUN_0031b838(Self *self, Vtx *a, Vtx *out, Vtx *c) {
    Vtx *src;
    Vtx *out1;
    u32 i;

    vu0_begin_strip(self->m390, a, out, c);
    a++;
    c++;
    out1 = out + 1;
    FUN_0039ef40(a, out1, c, a + 1, out + 2, c + 1);
    vu0_run_strip_buffer();
    a += 2;
    src = out + 3;
    c += 2;
    for (i = 3; i < (u32)(self->count - 1); i += 2) {
        FUN_0039ef40(a, src, c, a + 1, src + 1, c + 1);
        vu0_run_strip_buffer();
        a += 2;
        vu0_read_strip_vertices(out, out1);
        out += 2;
        out1 += 2;
        src += 2;
        c += 2;
    }
    FUN_0039ef40(a, src, c, a, src, c);
    vu0_run_strip_buffer();
    vu0_read_strip_vertices(out, out1);
#ifdef __mips__
    asm volatile("qmtc2.i $0,$vf0");
#endif
    D_003F9E98 = D_003F9E98 == 0;
    vu0_read_strip_vertices(out + 2, out1 + 2);
}
