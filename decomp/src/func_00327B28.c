/* Nome do tipo de personagem Flash (campo +0). */
extern char D_003FA0B8[], D_003FA0C0[], D_003FA0C8[], D_003FA0D0[], D_003FA0D8[];
extern char D_003FA0E0[], D_003FA0E8[], D_003ECC98[], D_003FA0F0[];

char *func_00327B28(unsigned int *self)
{
    switch (*self) {
    case 2: return D_003FA0B8;
    case 8: return D_003FA0C0;
    case 3: return D_003FA0C8;
    case 0: return D_003FA0D0;
    case 1: return D_003FA0D8;
    case 7: return D_003FA0E0;
    case 4: return D_003FA0E8;
    case 5: return D_003ECC98;
    case 6:
    default: return D_003FA0F0;
    }
}
