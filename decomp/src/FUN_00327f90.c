struct O;
#ifdef __mips__
extern void FUN_0033f940(unsigned int color, unsigned char *a, unsigned char *r, unsigned char *g, unsigned char *b);
#else
extern void FUN_0033f940(unsigned long long color, unsigned char *a, unsigned char *r, unsigned char *g, unsigned char *b);
#endif
extern unsigned char FUN_00327e28(struct O *o, unsigned char k);
extern unsigned char FUN_00327e88(struct O *o, unsigned char k);
extern unsigned char FUN_00327ee8(struct O *o, unsigned char k);
extern unsigned char FUN_00327f48(struct O *o, unsigned char k);

unsigned int FUN_00327f90(struct O *o, unsigned int color)
{
    unsigned char a, r, g, b;
    unsigned char r2, g2, b2, a2;

    FUN_0033f940(color, &a, &r, &g, &b);
    r2 = FUN_00327e28(o, r);
    g2 = FUN_00327e88(o, g);
    b2 = FUN_00327ee8(o, b);
    a2 = FUN_00327f48(o, a);
    return (a2 << 24) | (b2 << 16) | (g2 << 8) | r2;
}
