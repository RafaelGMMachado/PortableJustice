#include "../include/function_names.h"
#include "../include/common.h"

struct func_001CC760_Entry {
    u8 pad00[0x0C];
    f32 output;
    f32 current;
    u8 pad14[0xA4];
};
struct func_001CC760_Object {
    u8 pad00[0x368];
    s32 idx;
};
extern struct func_001CC760_Entry D_006C2D60[];

static inline f32 min_(f32 a, f32 b) { return a < b ? a : b; }

void Player_v10(struct func_001CC760_Object *arg0, f32 arg1)
{
    D_006C2D60[arg0->idx].output = min_(arg1, D_006C2D60[arg0->idx].current);
}
