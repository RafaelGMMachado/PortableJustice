#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7B28, 4");
asm(".extern D_003F7BC0, 1");
asm(".extern D_003F7BC1, 1");
asm(".extern D_003F7BD0, 4");
asm(".extern D_003F7BD4, 4");
asm(".extern D_003F7BE7, 1");
asm(".extern D_003F7BE8, 4");
asm(".extern D_003F7BEC, 4");

typedef struct Slot5ada50 {
    char name[0x10];
    void *unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Slot5ada50;

extern s32 D_003F7B28;
extern s8 D_003F7BC0;
extern s8 D_003F7BC1;
extern s32 D_003F7BD0;
extern s32 D_003F7BD4;
extern s8 D_003F7BE7;
extern void *D_003F7BE8;
extern s32 D_003F7BEC;
extern s8 *D_003FADFC;
extern char D_003D0478[];
extern char D_003D0490[];
extern char D_003D04A0[];
extern char D_005ADA00[];
extern Slot5ada50 D_005ADA50[];

extern s32 sceCdSync(s32);
extern s32 sceCdGetError(void);
extern void FUN_00175df0(void);
extern s32 sceCdStRead(s32, s32, s32, s32 *);
extern s32 FUN_001a2eb8(void);
extern void debug_print(s32, const char *, ...);
extern s32 FUN_00175520(void *);
extern void FUN_00350a48(const char *, ...);
extern void FUN_00174ff0(void *, s32);
extern char *lib_strcpy(char *, const char *);

void FUN_00176878(s32 unused) {
    void *p;

    if (D_003F7BC0 == 1) {
        if (D_003F7BC1 == 0) {
            if (sceCdSync(1) == 0) {
                if (sceCdGetError() != 0) {
                    debug_print(2, D_003D0478);
                    FUN_00175df0();
                } else {
                    *D_003FADFC = 1;
                    D_003F7BC0 = 0;
                }
            }
        } else if (D_003F7BD4 > 0) {
            s32 mode = 0;
            s32 n = sceCdStRead(D_003F7BD4 >> 11, D_003F7BD0, 0, &mode) << 11;

            D_003F7BD4 -= n;
            D_003F7BD0 += n;
            if (D_003F7BD4 == 0) {
                *D_003FADFC = 1;
                D_003F7BC0 = 0;
            }
        }
    }
    p = D_003F7BE8;
    if (p != 0 && D_003F7BE7 != 0) {
        char *name = D_005ADA00;
        s32 size = D_003F7BEC;
        s32 t = FUN_001a2eb8();
        s32 used;
        s32 rest;

        debug_print(2, D_003D0490, name);
        used = FUN_00175520(p);
        FUN_00350a48(D_003D04A0, name);
        rest = used - 0x100;
        size -= rest;
        FUN_00174ff0(p, size);
        D_005ADA50[D_003F7B28].unk18 = size;
        t -= FUN_001a2eb8();
        D_005ADA50[D_003F7B28].unk1C = t;
        D_005ADA50[D_003F7B28].unk14 = 0;
        D_005ADA50[D_003F7B28].unk20 = 0;
        lib_strcpy(D_005ADA50[D_003F7B28].name, name);
        D_003F7BE8 = 0;
        D_003F7BE7 = 0;
        D_005ADA50[D_003F7B28].unk10 = p;
        D_005ADA50[D_003F7B28].unk24 = 1;
        D_003F7B28++;
    }
}
