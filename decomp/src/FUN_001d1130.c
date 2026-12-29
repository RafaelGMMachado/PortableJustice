#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Pair { s32 v; s32 w; } Pair;

typedef struct Actor {
    char *vt;               /* 0x000 */
    char pad4[0x25C];
    Pair *table;            /* 0x260 */
    char pad264[0x104];
    s32 id;                 /* 0x368 */
} Actor;

typedef struct Self {
    Actor *actor;           /* 0x00 */
    char pad4[0x4C];
    s8 type;                /* 0x50 */
} Self;

typedef struct { s32 hero; char pad[0xB4]; } Player;
extern Player D_006C2D60[];

s32 FUN_001085f8(void *a);
s32 FUN_00167d10(void);
s32 FUN_0021a938(void);
void FUN_00122d40(Actor *a, s32 n, s32 v);
void FUN_00122e00(void *t, s32 n, s32 a, s32 b);
void *handle_target(void **h);
void FUN_0012f060(Actor *a, s32 n, s32 b);

static inline s32 hero_of(Actor *a)
{
    return D_006C2D60[a->id].hero;
}

static inline void **target_of(Actor *a)
{
    VE *e = VENT(a, 0x128);
    void *s = e->f((char *)a + e->d);
    VE *e2 = VENT(s, 0x18);
    return (void **)e2->f((char *)s + e2->d);
}

void FUN_001d1130(Self *self, void *arg, s32 slot)
{
    s32 n = 0;

    switch (self->type) {
    case 0:
    case 1:
    case 2:
    case 6:
    case 7:
        n = FUN_001085f8(arg) >> 1;
        break;
    case 3:
    case 4:
    case 5:
        n = FUN_001085f8(arg) - 0xF;
        break;
    }
    if (hero_of(self->actor) == 3 && FUN_00167d10() == 0xB && FUN_0021a938())
        return;
    FUN_00122d40(self->actor, n, self->actor->table[slot].v);
    if (self->type == 6) {
        if (*target_of(self->actor))
            FUN_00122e00(handle_target(target_of(self->actor)), n, 0, 1);
    }
    if (hero_of(self->actor) == 6)
        FUN_0012f060(self->actor, n, 0);
}
