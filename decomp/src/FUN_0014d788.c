asm(".extern D_003F73F8, 4");
asm(".extern D_003F73FC, 4");
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef int s64 __attribute__((mode(DI)));

typedef struct Packet { s64 *cur; s32 pad4; s64 *tag; } Packet;

extern Packet D_00572860;
extern s32 D_003F73F8;
extern s32 D_003F73FC;
extern s32 D_003FAAF8;
extern u16 *D_003FAB04;
extern s32 D_003FAB08;
extern s32 D_003FAB0C;

void FUN_0014d788(s32 arg0, s32 arg1, s32 arg2)
{
    *D_003FAB04 += D_003FAB08 * 2;
    D_003FAB0C += D_003FAB08 * 2;
    D_003FAB08 = 0;

    D_00572860.cur[0] = (s64)0x8000 << 45;
    D_00572860.cur[1] = 0xE;
    D_00572860.tag = D_00572860.cur;
    D_00572860.cur += 2;
    ((s32 *)D_00572860.cur)[0] = arg0;
    ((s32 *)D_00572860.cur)[1] = 0;
    D_00572860.cur[1] = 1;
    D_00572860.cur += 2;
    *D_00572860.tag |= ((((char *)D_00572860.cur - (char *)D_00572860.tag) >> 3) - 2) >> 1;

    D_003FAB04 = (u16 *)D_00572860.cur;
    D_00572860.cur[0] = ((s64)0x9000 << 46) | 0x8000;
    D_00572860.cur[1] = 0x53;
    D_00572860.cur += 2;
    D_003FAB0C += 3;
    if (arg2 == 0) {
        D_003FAAF8 = arg0;
        D_003F73FC = arg1;
        asm("");
        D_003F73F8 = D_003F73FC;
    }
}
