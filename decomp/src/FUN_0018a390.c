#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7E10, 1");
asm(".extern D_003F7E08, 4");

typedef struct {
    s32 a;
    s32 b;
} PadAxis;

typedef struct {
    s32 f0;
    s32 t4;
    s32 t8;
    u32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 f28[4];
} Pad;

typedef struct {
    u32 buttons;
    f32 lx;
    f32 ly;
    f32 rx;
    f32 ry;
} PadOut;

typedef struct {
    u8 b[8];
} PadBuf;

extern u8 D_003F7E10;
extern void (*D_003F7E08)(s32, Pad *);
extern s8 D_003F7D52;
extern s8 D_003FAF90[2];
extern Pad D_005ECA50[2];
extern Pad D_005CE798[2];
extern PadOut D_005ECA28[2];
extern PadAxis D_005ECAC0[2];

extern void lib_memset(void *, s32, s32);
extern void pad_set_names(void);
extern s32 pad_read(s32, PadBuf *);
extern void pad_input_update(Pad *, PadBuf *, PadAxis *);
extern f32 FUN_0018a8b0(f32);

void pad_read_all(void)
{
    PadBuf buf;
    s32 i;
    u8 frame = D_003F7E10;

    D_003F7E10 = frame + 1;
    if ((s8)frame % 60 == 0) {
        pad_set_names();
    }
    for (i = 0; i < 2; i++) {
        lib_memset(&buf, 0, 8);
        if (pad_read(D_003FAF90[i], &buf)) {
            D_005ECA50[i].t4 = 15;
        } else {
            buf.b[2] = 0x7F;
            buf.b[3] = 0x7F;
            buf.b[4] = 0x7F;
            buf.b[5] = 0x7F;
            if (--D_005ECA50[i].t4 < 0) {
                D_005ECA50[i].t4 = 0;
            }
        }
        pad_input_update(&D_005ECA50[i], &buf, &D_005ECAC0[i]);
        {
            u32 *bt;
            f32 *lx;
            f32 *ly;
            f32 *rx;
            f32 *ry;
            s32 *t4;
            bt = &D_005ECA50[i].fC;
            D_005ECA28[i].buttons = *bt;
            lx = &D_005ECA50[i].f18;
            D_005ECA28[i].lx = *lx;
            ly = &D_005ECA50[i].f1C;
            D_005ECA28[i].ly = *ly;
            rx = &D_005ECA50[i].f20;
            D_005ECA28[i].rx = *rx;
            ry = &D_005ECA50[i].f24;
            D_005ECA28[i].ry = *ry;
            t4 = &D_005ECA50[i].t4;
            if (*t4 == 0) {
                *lx = *ly = *rx = *ly = 0.0f;
            }
            if (*t4 != 0
                && (*bt != 0
                    || FUN_0018a8b0(*lx) != 0.0f
                    || FUN_0018a8b0(*ly) != 0.0f
                    || FUN_0018a8b0(*rx) != 0.0f
                    || FUN_0018a8b0(*ry) != 0.0f)) {
                D_005ECA50[i].t8 = 300;
            } else if (--D_005ECA50[i].t8 < 0) {
                D_005ECA50[i].t8 = 0;
            }
        }
        if (D_003F7D52 == 0) {
            D_005CE798[i] = D_005ECA50[i];
        }
        if (D_003F7E08 != 0) {
            D_003F7E08(i, &D_005ECA50[i]);
        }
    }
}
