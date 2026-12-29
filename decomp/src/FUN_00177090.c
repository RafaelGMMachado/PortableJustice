#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7B20, 4");
extern s32 D_003F7B20;
extern s32 lump_get_entry(s32, s32, s32);

struct C { s32 stamp; s32 a; s32 b; s32 result; };

s32 FUN_00177090(struct C *c)
{
    s32 *r = &c->result;
    if (c->stamp != D_003F7B20) {
        *r = lump_get_entry(c->a, c->b, 1);
        c->stamp = D_003F7B20;
    }
    return c->result;
}
