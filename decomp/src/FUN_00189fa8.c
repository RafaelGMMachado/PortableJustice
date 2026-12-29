extern int D_003F7DF8;
extern char D_005ECA50[];
asm(".extern D_003F7DF8, 4");

void FUN_00189fa8(int i, float t)
{
#ifndef __mips__
    if (i < 0)
        return; /* sem jogador, o console escreve antes da tabela, onde nada usa */
#endif
    if (D_003F7DF8) {
        int n = (int)(t * 60.0f);
        char *b = D_005ECA50;
        int *p;
        b = b + 0x28;
        p = (int *)(b + i * 0x38);
        if (*p < n)
            *p = n;
    }
}
