typedef int s32;

struct E { char p[0x1030]; s32 f1030; s32 pad; };

extern struct E D_005F4558[];
asm(".extern D_003F7E98, 4");
extern s32 D_003F7E98;

void FUN_0018ac50(void)
{
    s32 i = 0;

    do {
        D_005F4558[i].f1030 = 0;
        i++;
    } while (i < 16);
    D_003F7E98 = 1;
}
