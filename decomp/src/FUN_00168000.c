#include "../include/function_names.h"
extern short D_003F7982;
asm(".extern D_003F7982, 2");
extern signed char D_003F78BF;
asm(".extern D_003F78BF, 1");
extern signed char D_003F7984;
asm(".extern D_003F7984, 1");
extern int D_003F7988;
asm(".extern D_003F7988, 4");
extern void *D_003F7378;
extern char D_00575C08[];
extern int FUN_0019a250(void);
extern void text_batch_begin(void *, int, int, int);
extern void FUN_0014f0b0(int, int, char *, int);
extern void text_batch_end(void);
extern int FUN_0014df28(void *, char *, int);
extern void FUN_001b0e00(int, int, int, int, int, int, int, int, int, int);

/* std::max do C++: por referência, com os valores em inline para ficarem na pilha. */
static inline int *maxRef(int *a, int *b)
{
    return (*a < *b) ? b : a;
}

static inline int imax(int a, int b)
{
    return *maxRef(&a, &b);
}
static inline void box(int width, int style, int color)
{
    FUN_001b0e00(0x12C - width / 2, 0x38, width + 0x28, 0x20, style, color, 0, 0, 0, 0);
}
void FUN_00168000(void)
{
    if (D_003F7982 > 0 && (D_003F78BF == 0 || D_003F7984 != 0) && FUN_0019a250() == 0) {

        if (D_003F7982 < 0x20)
            D_003F7988 = D_003F7982 * 4;
        else
            D_003F7988 = D_003F7988 + 4;
        if (D_003F7988 > 0x80)
            D_003F7988 = 0x80;
        text_batch_begin(D_003F7378, D_003F7984 ? 7 : 6, (D_003F7988 << 24) | 0x1E6464, -1);
        FUN_0014f0b0(0x140, 0x4E, D_00575C08, 1000000);
        text_batch_end();
        {
        int width = imax(0x12C, FUN_0014df28(D_003F7378, D_00575C08, 1000000));
        FUN_001b0e00(0x12C - width / 2, 0x38, width + 0x28, 0x20, D_003F7984 ? 7 : 6, (D_003F7988 / 2) << 24, 0, 0, 0, 0);
        }
    }
}
