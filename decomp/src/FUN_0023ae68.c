extern int D_003F736C;

void FUN_0023ae68(char *o)
{
    if ((*(int *)(o + 0x34) - 1) < D_003F736C) {
        char *t = *(char **)(o + 0x2C);
        int delta = *(short *)(t + 0x10);
        t = *(char **)(t + 0x14);
        ((void (*)())t)(o + delta);
    }
}
