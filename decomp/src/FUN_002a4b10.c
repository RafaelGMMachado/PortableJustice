struct V { int a; int b; int c; } __attribute__((packed, aligned(4)));
struct O { char pad[0x1A0]; int f1a0; char pad2[0x20]; struct V v; };
extern void FUN_002a4a28(struct O *, void *, int);

void FUN_002a4b10(struct O *o, struct V *v, int arg)
{
    o->v = *v;
    FUN_002a4a28(o, 0, arg);
    o->f1a0 = 1;
}
