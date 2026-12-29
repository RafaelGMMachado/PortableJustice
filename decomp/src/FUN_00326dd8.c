#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj {
    s32 type;
    u16 id;
    char pad6[0x22];
    s32 f28;
    const void *vt;
    s32 f30;
    s32 f34;
    s32 f38[16];
    s32 f78;
    s32 f7C;
    s64 f80;
} Obj;

extern const char D_003C7990[];
extern Obj *FCharacter_construct(Obj *, s32, u16);
extern void *lib_memset(void *, s32, u32); /* memset */

Obj *FBitmap_construct(Obj *self, u16 id) {
    FCharacter_construct(self, 2, id);
    self->vt = D_003C7990;
    self->f28 = 0;
    self->f30 = 0;
    self->f34 = 0;
    self->f80 = 0;
    self->f78 = 0;
    lib_memset(self->f38, 0, 0x40);
    return self;
}
