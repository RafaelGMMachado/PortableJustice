#include "../include/common.h"

asm(".extern D_003F7C00, 4");
asm(".extern D_003F7B28, 4");
asm(".extern D_003F7B2C, 4");
asm(".extern D_003F7BE7, 1");
asm(".extern D_003F7BE8, 4");
asm(".extern D_003F7BEC, 4");

typedef struct Slot5ada50 {
    char name[0x28];
} Slot5ada50;

extern s32 D_003F7C00;
extern s32 D_003F7B28;
extern s32 D_003F7B2C;
extern s8 D_003F7BE7;
extern void *D_003F7BE8;
extern s32 D_003F7BEC;
extern u8 D_003F5A81[];
extern char D_003D05B0[];
extern char D_003D05E8[];
extern char D_005ADA00[];
extern Slot5ada50 D_005ADA50[];

extern s32 FUN_00176b68(const char *);
extern void FUN_00380ec0(s32, const char *, ...);
extern s32 FUN_00176280(const char *, s32 *, s32 *, s32);
extern void FUN_00176cf8(const char *);
extern char *FUN_003750c0(char *, const char *);
extern void *FUN_00174f88(s32, const char *);
extern void FUN_00176720(const char *, void *, s32, s32);
extern void FUN_00176878(s32);

s32 FUN_00176d48(const char *name) {
    char buf[16];
    s32 pos;
    s32 size;
    void *p;
    s32 i;
    s32 r;

    for (i = 0; name[i] != 0; i++) {
        s32 c = name[i];
        s32 lower = c + 0x20;

        if (!(D_003F5A81[c] & 1)) {
            lower = c;
        }
        buf[i] = lower;
    }
    buf[i] = 0;
    r = FUN_00176b68(buf);
    if (r == 0) {
    if (D_003F7C00 == 0) {
        FUN_00380ec0(2, D_003D05B0, buf);
    }
    FUN_00380ec0(2, D_003D05E8, buf);
    if (FUN_00176280(buf, &pos, &size, 0) == 0) {
        return 0;
    }
    FUN_00176cf8(buf);
    FUN_003750c0(D_005ADA50[D_003F7B28].name, buf);
    p = FUN_00174f88(((size + 0x7FF) & ~0x7FF) | 0x100, D_005ADA50[D_003F7B28].name);
    FUN_00176720(buf, p, 0, 0);
    D_003F7BE8 = p;
    D_003F7BEC = size;
    D_003F7BE7 = 1;
    FUN_003750c0(D_005ADA00, buf);
    FUN_00176878(0);
    D_003F7B2C = 0;
    r = FUN_00176b68(buf);
    }
    return r;
}
