typedef int s32;
struct B { char c[0x60]; };
extern struct B D_004BFEC0;
s32 FUN_001109d8(char *d) { char *s = d; *(struct B *)d = D_004BFEC0; d += 0x60; return d - s; }
