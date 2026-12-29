#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_002cc2f0: escolhe o alvo entre os dois jogadores (o mais perto que nao esteja caido). */

typedef struct { s16 d; s16 i; void *f; } VE;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL(o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((void *(*)(void *))e_->f)(o_ + e_->d); })

typedef struct { char p0[0x6C]; void *obj; char p70[0x48]; } Player;   /* 0xB8 por jogador */

extern Player D_006C2D60[];
extern f32 FUN_002ca018(void *, u32);
extern s64 actor_get_flags(void *);
extern void handle_set(void *, void *);

void FUN_002cc2f0(void *self)
{
    void *h = VCALL(VCALL(VCALL(VCALL(self, 0x120), 0x48), 0x30), 0x30);
    f32 d0 = FUN_002ca018(self, 0);
    f32 d1 = FUN_002ca018(self, 1);

    if (D_006C2D60[0].obj && (actor_get_flags(D_006C2D60[0].obj) & 0x800000))
        handle_set(h, D_006C2D60[1].obj);
    else if (D_006C2D60[1].obj && (actor_get_flags(D_006C2D60[1].obj) & 0x800000))
        handle_set(h, D_006C2D60[0].obj);
    if (d0 < d1 && D_006C2D60[0].obj && !(actor_get_flags(D_006C2D60[0].obj) & 0x800000))
        handle_set(h, D_006C2D60[0].obj);
    else if (D_006C2D60[1].obj && !(actor_get_flags(D_006C2D60[1].obj) & 0x800000))
        handle_set(h, D_006C2D60[1].obj);
}
