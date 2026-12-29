typedef int s32;
struct B { char c[0x80]; };
extern struct B D_00575DD0;
extern s32 D_003FAD8C;

s32 FUN_00171bc0(char *d) {
    d += 4;
    D_003FAD8C = *(s32 *)(d - 4);
    D_00575DD0 = *(struct B *)d;
    return 0x84;
}
