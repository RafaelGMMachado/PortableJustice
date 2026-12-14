struct VEnt { short delta; short index; void *(*fn)(); };

extern char D_003EAE50[];
extern char D_003EAE90[];
extern char D_003EAEA0[];
extern char D_003EAEB0[];
extern char D_003F9DD0[];
extern void *FUN_00176f38(void *, void *, int);
extern void FUN_00106a88(void *, void *, int, float);

void FUN_0030f198(void ***arg0)
{
    void **s0;
    void **v1;
    void **r1;
    void **r2;
    void **r3;
    char *a1 = 0;

    switch (((int *)arg0)[2]) {
    case 0: a1 = D_003EAE90; break;
    case 1: a1 = D_003F9DD0; break;
    case 2: a1 = D_003EAEA0; break;
    case 3: a1 = D_003EAEB0; break;
    }
    s0 = FUN_00176f38(D_003EAE50, a1, 1);
    v1 = *arg0;
    r1 = ((struct VEnt *)*v1)[36].fn((char *)v1 + ((struct VEnt *)*v1)[36].delta);
    r2 = ((struct VEnt *)*r1)[8].fn((char *)r1 + ((struct VEnt *)*r1)[8].delta);
    r3 = ((struct VEnt *)*r2)[11].fn((char *)r2 + ((struct VEnt *)*r2)[11].delta);
    FUN_00106a88(r3, s0, 0x803, 0.1f);
}
