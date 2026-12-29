typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern u8 D_003A63E8[];
extern void FUN_001c02c8(s32, u8);
extern void FUN_001aa3b0(s32, s32);

void FUN_001c0070(s32 id, u8 v) {
    D_003A63E8[id - 1] = v;
    if (v) {
        switch (id) {
        case 1:
            FUN_001c02c8(1, 1);
            break;
        case 2:
            FUN_001c02c8(4, 1);
            break;
        case 3:
            FUN_001c02c8(5, 1);
            break;
        case 4:
            FUN_001c02c8(6, 1);
            break;
        case 5:
            FUN_001aa3b0(10, 5);
            break;
        case 6:
            FUN_001c02c8(1, 2);
            break;
        case 7:
            FUN_001c02c8(5, 2);
            break;
        case 8:
            FUN_001c02c8(0, 1);
            break;
        case 9:
            FUN_001c02c8(6, 2);
            break;
        case 10:
            FUN_001c02c8(3, 1);
            break;
        case 11:
            FUN_001c02c8(4, 2);
            break;
        case 12:
            FUN_001aa3b0(12, 5);
            break;
        case 13:
            FUN_001aa3b0(7, 5);
            break;
        case 14:
            FUN_001c02c8(2, 1);
            break;
        case 15:
            FUN_001c02c8(3, 2);
            break;
        case 16:
            FUN_001c02c8(0, 2);
            break;
        case 17:
            FUN_001aa3b0(11, 5);
            break;
        case 18:
            FUN_001c02c8(2, 2);
            break;
        case 19:
            FUN_001aa3b0(9, 5);
            break;
        case 20:
            FUN_001aa3b0(8, 5);
            break;
        case 21:
            FUN_001c02c8(0, 3);
            break;
        case 22:
            FUN_001aa3b0(13, 5);
            break;
        case 23:
            FUN_001aa3b0(14, 5);
            break;
        }
    }
}
