struct Q { char p[0x70]; int f70; };
extern int D_003F98E0;
extern int D_006CA758[];
extern struct Q *FUN_0025a298(int *);
extern int FUN_00378d18(void *, int);
asm(".extern D_003F98E0, 4");

int FUN_002a0c28(void *name)
{
    int i = 0;
    int found = -1;
    while (i < D_003F98E0) {
        int *p = D_006CA758 + i;
        struct Q *q = 0;
        if (*p)
            q = FUN_0025a298(p);
        if (FUN_00378d18(name, q->f70) == 0) {
            found = i;
            break;
        }
        i++;
    }
    return found;
}
