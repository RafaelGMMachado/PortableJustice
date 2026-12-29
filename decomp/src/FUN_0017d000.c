/* Imprime o uso de um heap de blocos: capacidade, pico e bytes em uso. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    u8 pad00[8];
    s32 perPage;    /* +8 */
    s32 blockSize;  /* +0xC */
    u8 pad10[8];
    s32 pages;      /* +0x18 */
    s32 peak;       /* +0x1C */
    s32 inUse;      /* +0x20 */
    char name[1];   /* +0x24 */
} Pool;

extern char D_003D1708[];
extern char D_003D1748[];
extern char D_003D1768[];
extern char D_003D1790[];
extern char D_003D17D0[];
extern char D_003D17F0[];
extern char D_003D1810[];
extern char D_003D1828[];
extern char D_003D1868[];
extern char D_003D18B0[];
extern char D_003D18F0[];
extern char D_003D1950[];

extern void FUN_0017b350(char *name);
extern void debug_print(s32 channel, const char *fmt, ...);
extern f64 lib_fptodp(f32 value);

void FUN_0017d000(Pool *pool)
{
    s32 total;
    s32 peakBytes;
    s32 usedBytes;
    s32 usedFree;
    f32 ftotal;

    FUN_0017b350(pool->name);
    total = pool->blockSize * pool->perPage * pool->pages;
    usedBytes = pool->blockSize * pool->inUse;
    peakBytes = pool->blockSize * pool->peak;
    debug_print(32, D_003D1708);
    debug_print(32, D_003D1748, pool->name);
    debug_print(32, D_003D1768, pool->peak);
    ftotal = total;
    debug_print(32, D_003D1790, pool->inUse);
    usedFree = total - usedBytes;
    debug_print(32, D_003D17D0, pool->pages);
    debug_print(32, D_003D17F0, pool->perPage);
    debug_print(32, D_003D1810, pool->blockSize);
    debug_print(32, D_003D1828, peakBytes);
    debug_print(32, D_003D1868, total);
    debug_print(32, D_003D18B0, total - peakBytes, lib_fptodp((f32)(total - peakBytes) / ftotal));
    debug_print(32, D_003D18F0, usedFree, lib_fptodp((f32)usedFree / ftotal));
    debug_print(32, D_003D1950);
}
