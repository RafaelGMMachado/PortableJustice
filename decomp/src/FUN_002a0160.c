#include "../include/function_names.h"
#include "../include/target_mask.h"
struct Vec { int a; int b; int c; } __attribute__((packed, aligned(4)));
extern char D_003E5138[], D_003E5148[], D_003E5158[], D_003BF7A8[];
extern void PhProp_construct_0029e230(int *, struct Vec *, float, char *, char *, char *, TargetMask, int, int);

int *LooseRockChunk_construct(int *self, struct Vec *src, int mode)
{
    struct Vec v = *src;
    PhProp_construct_0029e230(self, &v, 1.25f, D_003E5138, D_003E5148, D_003E5158, mode, 0x810A, 0);
    *(char **)self = D_003BF7A8;
    return self;
}
