#include "../include/function_names.h"
struct E { char pad[0x38]; };
extern struct E D_005ECA50[];

struct E *pad_input(int i)
{
    return &D_005ECA50[i];
}
