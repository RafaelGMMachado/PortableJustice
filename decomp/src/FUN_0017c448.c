/* realloc global: gancho externo, bloco atual se couber, senao aloca, copia e libera. */
#include "../include/function_names.h"
asm(".extern D_003F7CB0, 4");
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct Heap {
    u8 pad00[0xC];
    u32 blockSize;          /* 0x0C */
    u8 pad10[0x38];
} Heap;                     /* 0x48 */

typedef struct {
    void *a;
    void *(*resize)(void *ptr, u32 size);
} Hooks;

extern Hooks *D_003FAEEC;
extern s32 D_003F7CB0;
extern Heap D_005CE378[];
extern Heap D_005CE6D8;
extern char D_003F7CA0[];
extern u32 FUN_0017c200(void *ptr);
extern void FUN_0017b938(Heap *heap, void *ptr, u32 size, s32 flag);
extern void *heap_alloc(u32 size, const char *name, s32 flag);
extern void lib_memcpy(void *dst, const void *src, u32 n);
extern void heap_release(void *ptr);

static inline u32 *umin(u32 *a, u32 *b)
{
    u32 x = *a;
    u32 y = *b;

    return y < x ? b : a;
}

void *FUN_0017c448(void *ptr, u32 size)
{
    struct { u32 pad; u32 n; u32 old; } l; /* o original deixa sp+0 sem uso */
    void *mem;
    u32 *want;
    u32 *have;

    l.n = size;
    if (ptr == 0)
        return 0;
    if (D_003FAEEC != 0)
        return D_003FAEEC->resize(ptr, l.n);
    l.old = FUN_0017c200(ptr);
    if (l.old >= l.n) {
        if ((D_005CE378 + D_003F7CB0)->blockSize < l.old)
            FUN_0017b938(&D_005CE6D8, ptr, l.n, 0);
        return ptr;
    }
    mem = heap_alloc(l.n, D_003F7CA0, 0);
    want = &l.n;
    have = &l.old;
    lib_memcpy(mem, ptr, *umin(want, have));
    heap_release(ptr);
    return mem;
}
