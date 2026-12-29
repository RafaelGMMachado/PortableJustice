#include "../include/function_names.h"
typedef int s32; typedef unsigned char u8;

typedef struct { u8 pad00[0x6C]; void *obj; s32 busy; u8 pad74[0x44]; } Slot;

asm(".extern D_003FABF0, 4");
extern s32 D_003FABF0;
extern s32 D_003FAC4C;
extern s32 D_003FA174;
extern Slot D_006C2D60[];
extern s32 FUN_0015ebf8(void);
extern s32 FUN_0014fd40(void);
extern signed char player_pad_index(s32 i);
typedef int s64 __attribute__((mode(DI)));
extern s64 actor_get_flags(void *obj);

static inline s32 test(void *o) { s64 f = actor_get_flags(o); s32 r = 1; if (f & 0x800000) r = 0; return r; }
static inline s32 flag(s32 i) { if (D_006C2D60[i].obj == 0 || D_006C2D60[i].busy != 0) return 0; return test(D_006C2D60[i].obj); }
s32 FUN_001cd970(s32 i)
{
    if (!FUN_0015ebf8()) {
        return flag(i);
    }
    if (FUN_0014fd40() || D_003FAC4C != 0)
        return player_pad_index(i) == D_003FA174;
    if (D_003FABF0 == 1)
        { if (player_pad_index(i)) return 0; }
    return 1;
}
