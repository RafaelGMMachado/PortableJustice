#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 count;
    s32 first;
} Strip;

extern void polygon_triangulate(s32, Strip *, void *, void *);
extern s32 FUN_00375a30(const char *, ...); /* printf */
extern const char D_003EF3D0[];

s32 FUN_003446c0(s32 n, void *a, void *b) {
    Strip s;

    if (n >= 0x100) {
        FUN_00375a30(D_003EF3D0, n, 0x100);
        return 0;
    }
    s.count = n;
    s.first = 0;
    polygon_triangulate(1, &s, a, b);
    return 1;
}
