#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *f; } VE;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL(o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((void *(*)(void *))e_->f)(o_ + e_->d); })

typedef struct { char p0[0x6C]; void *obj; char p70[0x48]; } Player;   /* 0xB8 por jogador */

extern Player D_006C2D60[];
extern u32 D_003F7278;
extern s64 actor_get_flags(void *);
extern void handle_set(void *, void *);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

void FUN_002cc4a0(void *self)
{
    void *h = VCALL(VCALL(VCALL(VCALL(self, 0x120), 0x48), 0x30), 0x30);
    s32 i = !((s32)(rnd() % 100) < 50);
    s32 j;
    asm("" : "=r"(i) : "0"(i));
    j = i ^ 1;

    if (D_006C2D60[i].obj && !(actor_get_flags(D_006C2D60[i].obj) & 0x800000))
        handle_set(h, D_006C2D60[i].obj);
    else if (D_006C2D60[j].obj && !(actor_get_flags(D_006C2D60[j].obj) & 0x800000))
        handle_set(h, D_006C2D60[j].obj);
}
