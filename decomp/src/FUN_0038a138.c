typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct T { s32 a, b, c; } T;

extern void FUN_00389ff8(T *first, s32 hole, s32 len, T *value, s32 cmp);

void FUN_0038a138(T *first, T *last) {
    s32 len;
    s32 parent;
    T v;

    len = last - first;
    if (len >= 2) {
        parent = (len - 2) / 2;
        for (;;) {
            v = first[parent];
            FUN_00389ff8(first, parent, len, &v, 0);
            if (parent == 0)
                break;
            parent--;
        }
    }
}
