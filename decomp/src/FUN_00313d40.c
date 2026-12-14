extern char D_003EB458[];
extern void FUN_002cae10(char *, char *);

void FUN_00313d40(char *o)
{
    int old = *(int *)(o + 0x4B0);
    *(int *)(o + 0x4B0) = 8;
    *(int *)(o + 0x4AC) = old;
    *(int *)(o + 0x490) = 1;
    *(int *)(o + 0x4B8) = 0;
    FUN_002cae10(o, D_003EB458);
}
