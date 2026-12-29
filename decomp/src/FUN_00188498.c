#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F7B20, 4");
extern s32 D_003F7B20;
extern s32 D_X[] asm("D_003F7B20");
extern s32 lump_get_entry(s32, s32, s32);

struct E { s32 key; s32 res; };

void FUN_00188498(struct E *self, s32 *src)
{
    if (src != 0) {
        s32 n = 1;
        if (src[1] != 0) {
        s32 *s = src + 1;
        struct E *d = self + 1;
        for (; *s != 0; s++, d++, n++)
            d->key = *s;
        }
        self[n].key = 0;
    }
    if (self != 0) {
        if (self->res != D_003F7B20) {
            struct E *p = self + 1;
            if (p->key != 0) {
                do {
                    p->res = lump_get_entry(self->key, p->key, 1);
                    p++;
                } while (p->key != 0);
            }
            self->res = D_X[0];
        }
    }
}
