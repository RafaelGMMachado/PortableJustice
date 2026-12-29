#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FA0FC, 4");
asm(".extern D_003FA160, 4");
asm(".extern D_003FA164, 4");
asm(".extern D_003FA174, 4");
asm(".extern D_003FA19C, 4");
asm(".extern D_003FA1A8, 4");
asm(".extern D_003FA1AC, 4");
asm(".extern D_003FA1B4, 4");
asm(".extern D_003FA1B8, 4");
asm(".extern D_003FA1D0, 4");
asm(".extern D_003FA1D4, 4");
asm(".extern D_003FA1A0, 1");

typedef struct { s32 f0; void *data; } Res;

extern s32 D_003F6EFC;
extern s32 D_003FA0FC;
extern s32 *D_003FA160;
extern s32 *D_003FA164;
extern s32 D_003FA174;
extern s32 D_003FA19C;
extern u8 D_003FA1A0;
extern s32 D_003FA1A8;
extern s32 D_003FA1AC;
extern s32 D_003FA1B4;
extern s32 D_003FA1B8;
extern void *D_003FA1D0;
extern s32 D_003FA1D4;
extern s8 D_003FA818;
extern u8 D_003F78BF;
extern s32 D_003F786C;
extern s32 D_003F7880;
extern s32 D_003F6DF8;
extern char D_003ED648[], D_003ED658[], D_003ED668[], D_003ED5C8[], D_003ED678[], D_003ED5D8[];
extern char D_004C2200[];

extern s32 FUN_0014fd48(void);
extern void FUN_0019bf68(s32 on);
extern Res *lump_find_entry(s32 a, s32 b, s32 c);
#ifdef __mips__
extern void FUN_001a43f8(void *data, f32 k, s32 a);
#else  /* no PC a ordem dos parâmetros é a da definição */
extern s32 FUN_001a43f8(void *data, void *a, f32 k);
#define FUN_001a43f8(data, k, a) FUN_001a43f8(data, a, k)
#endif
extern void FUN_00176d30(void);
extern void FUN_00176d40(void);
extern void *FUN_0017c778(s32 size);
extern void *lump_get_entry(const char *a, const char *b, s32 c);
extern void credits_build_lines(void *p, s32 v);
extern void FUN_00119820(void);
extern void FUN_0032f710(s32 *movie, s32 a, s32 b);

void FUN_0032fcb8(s8 mode)
{
    s32 loaded = FUN_0014fd48();

    if (D_003FA1A8)
        FUN_0019bf68(1);
    FUN_001a43f8(lump_find_entry(D_003F6EFC, D_003FA1D4, 1)->data, 1.0f, 0);
    D_003FA164 = 0;
    if (D_003FA160 == 0) {
        FUN_00176d30();
        D_003FA160 = FUN_0017c778(4);
        *D_003FA160 = 0;
        if (mode == 0) {
            D_003FA19C = 0;
            D_003FA1B4 = 0;
            D_003FA1D0 = lump_get_entry(D_003ED648, D_003ED658, 1);
            lump_get_entry(D_003ED668, D_003ED5C8, 1);
            credits_build_lines(D_004C2200, loaded);
            if (loaded)
                FUN_00119820();
        } else {
            lump_get_entry(D_003ED678, D_003ED5D8, 1);
        }
        FUN_00176d40();
    }
    D_003FA1A0 = D_003F78BF;
    D_003F78BF = 1;
    D_003F786C = 1;
    D_003FA0FC = 0;
    if (mode == 0)
        D_003FA174 = loaded ? 0 : -1;
    else
        D_003FA174 = 0;
    D_003FA818 = mode;
    D_003FA164 = D_003FA160;
    FUN_0032f710(D_003FA160, 0, 0);
    D_003FA1AC = 0;
    D_003FA1B8 = -1;
    D_003F7880 = 0;
    D_003F6DF8 = 0;
}
