#include "../include/function_names.h"
typedef int s32; typedef unsigned short u16; typedef char s8;

struct VEnt { short delta; short index; char *(*fn)(void *, s32, s32); };
struct G { struct VEnt *vt; };
typedef struct { u16 name[0x98 / 2]; } Slot;
typedef struct { char pad[0xBBC]; Slot slot[1]; } Self;

extern struct G *D_003F81D0;
extern void string_manager_create(void);
extern void FUN_00148668(u16 *dst, char *src, s32 n);

static inline char *lookup(s32 key)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0->vt[3].fn((char *)D_003F81D0 + D_003F81D0->vt[3].delta, key, 0);
}

void FUN_0016ce28(Self *self, s32 key, s32 i)
{
    if (key != 0) {
        u16 *dst = (u16 *)(i * 0x98 + (char *)self + 0xBBC);
        FUN_00148668(dst, lookup(key), 0x1F);
    } else {
        self->slot[0].name[0] = 0;
    }
}
