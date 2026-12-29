#include "../include/common.h"

struct O {
    char pad0[0x58];
    unsigned short u58;
    unsigned short u5A;
    int u5C;
    int u60;            /* 0x60 */
    char pad64[0xC];
    s64 u70;            /* 0x70 */
    char pad78[0x38];
    int uB0;            /* 0xB0 */
};

extern void FUN_00332028(struct O *o, unsigned short n);

void FUN_003322e0(struct O *o, unsigned short n, int mode)
{
    if (o != 0) {
        FUN_00332028(o, n);
        o->u58 = n;
        o->u5A = n;
        o->u60 = 1;
        if (mode == 1) {
            o->uB0 = mode;
        } else {
            o->uB0 = 0;
        }
        o->u70 = 0;
    }
}
