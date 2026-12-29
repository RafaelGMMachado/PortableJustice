#include "../include/function_names.h"
#include "../include/common.h"
struct Obj { char pad[0x40]; u64 f40; };

void GameObject_v10(struct Obj *o, int v)
{
    o->f40 = (o->f40 & ~(((u64)3) << 48)) | ((u64)(v & 3) << 48);
}
