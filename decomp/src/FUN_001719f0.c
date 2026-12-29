typedef signed char s8; typedef unsigned short u16;
typedef int s32;
typedef struct Item { u16 id, count; } Item;
extern Item D_00575DD0[];
extern struct { s32 n; } D_003FAD8C;
extern s8 *FUN_00171a88(u16);

s32 FUN_001719f0(void)
{
    s32 sum = 0;
    s32 i;

    for (i = 0; i < D_003FAD8C.n; i++) {
        if (*FUN_00171a88(D_00575DD0[i].id) == 'b')
            sum += D_00575DD0[i].count;
    }
    return sum;
}
