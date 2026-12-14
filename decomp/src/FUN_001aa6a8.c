/* FUN_001aa6a8: o "base - (-soma)" faz o ultimo addu somar a base em $v0 como no jogo (forma achada pelo
 * permuter automatico na FUN_001aa720). */
extern char D_003A5CE0[];

unsigned char FUN_001aa6a8(int a, int b)
{
    unsigned char *q = ((unsigned char *)D_003A5CE0) - (-((b * 0xB) + (a * 0x78)));
    return q[0x14];
}
