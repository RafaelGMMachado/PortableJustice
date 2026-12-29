#include "../include/common.h"

struct Sub { char pad[0x24]; };
struct O {
    int u0;
    int u4;            /* 0x04 */
    int u8;
    int uC;
    s64 u10;           /* 0x10 */
    int u18;
    char sub1C[0x18];  /* 0x1C */
    struct Sub sub34;  /* 0x34 */
    s64 u58;           /* 0x58 */
    unsigned short u60;
    unsigned short u62;
    int u64_;          /* 0x64 */
    int u68;
    int u6C;
};

extern void FUN_00329640(void *p);
extern void FUN_00327c50(struct Sub *p);
extern void FUN_00327c80(struct Sub *p);

struct O *FUN_00330e78(struct O *o)
{
    FUN_00329640(o->sub1C);
    FUN_00327c50(&o->sub34);
    o->u4 = 0;
    o->u68 = 0;
    FUN_00327c80(&o->sub34);
    o->u58 = 0;
    o->u60 = 0;
    o->u10 = 0;
    o->u64_ = 0;
    o->u6C = 0;
    return o;
}
