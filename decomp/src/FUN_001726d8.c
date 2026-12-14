/* FUN_001726d8: grava a cor de 4 canais nos globais D_003FADB8..BE. */
typedef unsigned short u16;

typedef struct { u16 r, g, b, a; } C4;

extern u16 D_003FADB8, D_003FADBA, D_003FADBC, D_003FADBE;

void FUN_001726d8(C4 *c)
{
    /* asm vazios (C23): só ordem; sem eles as quatro cargas sobem e o último sh vai para o delay slot */
    D_003FADB8 = c->r;
    asm("");
    D_003FADBA = c->g;
    asm("");
    D_003FADBC = c->b;
    asm("");
    D_003FADBE = c->a;
    asm("");
}
