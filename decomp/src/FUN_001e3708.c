#include "../include/common.h"

asm(".extern D_003FB270, 4");

typedef struct Obj1df088 {
    char pad0[0x1FC];
} Obj1df088;

extern s32 D_003FB270;
extern Obj1df088 D_006C3380[2];
extern Obj1df088 *FUN_001df088(Obj1df088 *);
extern void FUN_001e36a0(void);
extern s32 FUN_00376be0(void (*)(void));

Obj1df088 *FUN_001e3708(s32 index) {
    if (D_003FB270 == 0) {
        Obj1df088 *p = D_006C3380;
        s32 n = 1;

        do {
            FUN_001df088(p);
            n--;
            p++;
        } while (n != -1);
        D_003FB270 = 1;
        FUN_00376be0(FUN_001e36a0);
    }
    return &D_006C3380[index];
}
