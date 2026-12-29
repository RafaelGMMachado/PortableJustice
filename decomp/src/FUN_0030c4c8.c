#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj { char pad0[0x124]; s32 f124; } Obj;
extern char D_003EA6A8[];
extern char D_003EA778[];
extern s32 D_003FBB98;
void *handle_target(s32 *h);
void FUN_001a5a88(const char *a, const char *b, void *obj, f32 v);

void FUN_0030c4c8(Obj *self) {
    self->f124++;
    FUN_001a5a88(D_003EA6A8, D_003EA778, handle_target(&D_003FBB98), 1.0f);
}
