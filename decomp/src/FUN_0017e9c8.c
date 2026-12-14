asm(".extern D_003F7D28, 4");
typedef int s32;
extern s32 D_003F7D28;

void FUN_0017e9c8(s32 a0)
{
    s32 t[3];
    s32 *p;

    t[0] = 127;
    t[1] = a0;
    t[2] = 0;
    p = &t[1];
    if (a0 >= 127)
        p = &t[0];
    if (!(*p > 0))
        p = &t[2];
    D_003F7D28 = *p;
}
