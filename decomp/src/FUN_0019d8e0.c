asm(".extern D_003FB038, 4");

extern int D_003FB038;
extern char D_00683408[];

extern void FUN_0019d7c8(void *);
extern void FUN_0019d8b8(void);
extern void FUN_00376be0(void (*)(void));

char *FUN_0019d8e0(void)
{
    if (D_003FB038 == 0) {
        FUN_0019d7c8(D_00683408);

        D_003FB038 = 1;

        FUN_00376be0(FUN_0019d8b8);
    }

    return D_00683408;
}
