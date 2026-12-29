typedef int s32;
struct B { char c[0x60]; };
extern struct B D_004BFEC0;
s32 FUN_00110a88(char *d) { char *s = d; D_004BFEC0 = *(struct B *)d; d += 0x60; return d - s; }
