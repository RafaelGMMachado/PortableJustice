#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern char D_003B74B8[];

void FUN_0038c1e0(void *);
void heap_free(void *);
void FUN_0017c7e8(void *);

void HashTable_UnicodeHashKey_SharedString_destroy(void *arg0, s32 arg1)
{
    char *obj;
    char *vt;

    *(void **)((u8 *)arg0 + 0x38) = D_003B74B8;

    FUN_0038c1e0(arg0);

    heap_free(*(void **)arg0);

    obj = *(char **)((u8 *)arg0 + 0x28);
    if (obj != 0) {
        vt = *(char **)(obj + 0x44);
        ((void (*)(char *, s32))(*(void **)(vt + 0xC)))(obj + *(s16 *)(vt + 8), 3);
    }

    *(void **)((u8 *)arg0 + 0x28) = 0;

    if (arg1 & 1) {
        FUN_0017c7e8(arg0);
    }
}
