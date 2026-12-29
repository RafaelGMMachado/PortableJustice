struct O;
extern unsigned char FUN_00327e28(struct O *o, unsigned char k);
extern unsigned char FUN_00327e88(struct O *o, unsigned char k);
extern unsigned char FUN_00327ee8(struct O *o, unsigned char k);
extern unsigned char FUN_00327f48(struct O *o, unsigned char k);

unsigned int FUN_00328038(struct O *o)
{
    unsigned char r = FUN_00327e28(o, 0x80);
    unsigned char g = FUN_00327e88(o, 0x80);
    unsigned char b = FUN_00327ee8(o, 0x80);
    unsigned char a = FUN_00327f48(o, 0x80);

    return (a << 24) | (b << 16) | (g << 8) | r;
}
