typedef int s32;
typedef struct Names { char *p[3]; } Names;
extern Names D_003EA700[];
extern void *FUN_002a0c28(char *);
extern void FUN_002a0d88(void *, s32);
extern void FUN_002a0d08(void *, s32);

void FUN_0030be50(void *self, s32 on)
{
    Names names = D_003EA700[0];
    s32 i;

    for (i = 0; i < 3; i++) {
        void *h = FUN_002a0c28(names.p[i]);

        if (on)
            FUN_002a0d88(h, 0);
        else
            FUN_002a0d08(h, 0);
    }
}
