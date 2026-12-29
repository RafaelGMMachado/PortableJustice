typedef int s32;
struct B { char c[0x80]; };
extern struct B D_00575DD0;
extern s32 D_003FAD8C;

s32 FUN_00171b08(char *d) {
    *(s32 *)d = D_003FAD8C;
    *(struct B *)(d + 4) = D_00575DD0;
    return 0x84;
}
