extern int D_003F736C;

void FUN_002421c0(char *o)
{
    if (D_003F736C >= *(int *)(o + 0xB4)) {
        char *t = *(char **)(o + 0x2C);
        int delta = *(short *)(t + 0x10);
        t = *(char **)(t + 0x14);
        ((void (*)())t)(o + delta);
    }
}
