/* Quase: 2 de 33 instruções diferem. O jogo calcula (t << 16) != 0 com sll
   e um bnez; aqui sai andi + bne. Contadores de 16 bits com lh/lhu. */
struct Obj {
    char pad[0x368];
    int f368;
    char pad2[0x3D0 - 0x36C];
    short f3d0;
    short f3d2;
    short f3d4;
    char pad3[0x3D8 - 0x3D6];
    short f3d8;
};
extern void FUN_001c87a0(int, int);

void FUN_001c4f68(struct Obj *o)
{
    unsigned short t;

    if (o->f3d0 > 0) {
        t = (unsigned short)o->f3d0 - 1;
        o->f3d0 = t;
        if (t == 0)
            FUN_001c87a0(o->f368, 3);
    }
    if (o->f3d4 > 0)
        o->f3d4 = (unsigned short)o->f3d4 - 1;
    if (o->f3d2 > 0)
        o->f3d2 = (unsigned short)o->f3d2 - 1;
    if (o->f3d8 > 0)
        o->f3d8 = (unsigned short)o->f3d8 - 1;
}
