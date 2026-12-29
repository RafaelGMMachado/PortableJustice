#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FB270, 4");

typedef struct Obj1df088 {
    char pad0[0x1FC];
} Obj1df088;

extern s32 D_003FB270;
extern Obj1df088 D_006C3380[2];
extern Obj1df088 *StandardPlayerBot_construct(Obj1df088 *);
extern void FUN_001e36a0(void);
extern s32 lib_atexit(void (*)(void));

Obj1df088 *player_bot_get(s32 index) {
    if (D_003FB270 == 0) {
        Obj1df088 *p = D_006C3380;
        s32 n = 1;

        do {
            StandardPlayerBot_construct(p);
            n--;
            p++;
        } while (n != -1);
        D_003FB270 = 1;
        lib_atexit(FUN_001e36a0);
    }
    return &D_006C3380[index];
}
