/* FUN_00108510: destrutor. Solta o vínculo principal e os das entradas (cada objeto ligado tem o ponteiro
 * de volta zerado) e libera a memória se flags & 1. */
#include "../include/common.h"

typedef struct Target {
    char pad000[0x14];
    s32 f14;
    char pad018[0x5F8];
    s32 f610;
} Target;

typedef struct Link {
    Target *obj;
} Link;

typedef struct Entry {
    Link link;       /* 0x00 */
    char pad04[0x1C];
} Entry;

typedef struct Owner {
    Link link;       /* 0x0 */
    char pad04;
    s8 count;        /* 0x5 */
    char pad06[6];
    Entry entry[1];  /* 0xC */
} Owner;

extern void FUN_0017c7e8(void *p);

void FUN_00108510(Owner *self, s32 flags)
{
    s32 i;

    if (self->link.obj != 0) {
        self->link.obj->f610 = 0;
        self->link.obj = 0;
    }
    for (i = 0; i < self->count; i++) {
        if (self->entry[i].link.obj != 0) {
            self->entry[i].link.obj->f14 = 0;
            self->entry[i].link.obj = 0;
        }
    }
    if (flags & 1)
        FUN_0017c7e8(self);
}
