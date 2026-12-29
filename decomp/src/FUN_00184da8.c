#include "../include/function_names.h"
#include "../include/common.h"

/* Grava os objetos das duas grades e da lista solta; level > 0 descarta parte dos opcionais. */
asm(".extern D_003FAF6C, 4");

typedef struct Obj { char p0[0x2C]; char *name; } Obj;
typedef struct Node { struct Node *next, *prev; s32 f8; Obj *obj; } Node;
typedef struct It { Node *head; Node *cur; s32 c[6]; } It;

extern char D_005CE970[];
extern char D_005DCA70[];
extern s32 D_003FAF60;
extern s32 (*D_003FAF6C)(char *);

#ifdef __mips__
extern void FUN_00174ce0(It *, void *, s32);
#else
extern void FUN_00174ce0(It *, void *, long long);
#endif
extern void FUN_00174dc8(It *);
extern void FUN_00174d78(It *, s32);
extern s64 actor_get_flags(Obj *);
extern s32 FUN_00184bc0(Obj *, char *);

static inline void *cell(char *g, s32 x, s32 y) { return (char *)(y * 0x1E0 + (__SIZE_TYPE__)(g + x * 4)); }

static inline s32 keep(Obj *o, s32 level, s32 n)
{
    if (level != 0 && (actor_get_flags(o) & 0x3000000) && n % (level + 1) != 0
        && !((actor_get_flags(o) & 0x2000000) && level == 1))
        return 0;
    return 1;
}

#define EACH(list) \
    FUN_00174ce0(&it, list, 0); \
    for (n = it.cur; n; n = it.cur) { \
        Obj *o = n->obj; \
        if (!(FUN_00188fc8(o) & 0x4000000) && (D_003FAF6C == 0 || D_003FAF6C(o->name) == 0)) { \
            if (FUN_00188fc8(o) & 0x3000000) opt++; \
            if (keep(o, level, opt)) { \
                ++*count; \
                out += FUN_00184bc0(o, out); \
                if (out - start >= size - 0x200) { \
                    FUN_00174d78(&it, 2); \
                    return -1; \
                } \
            } else dropped++; \
        } \
        FUN_00174dc8(&it); \
    } \
    FUN_00174d78(&it, 2);

s32 FUN_00184da8(char *out, s32 size, s32 *count, s32 level, s32 *limit, s32 *skipped)
{
    It it;
    Node *n;
    char *start;
    s32 opt;
    s32 x, y;
    s32 dropped;

    *count = 0; start = out; opt = 0; dropped = 0;
    for (y = 0; y < 120; y++)
        for (x = 0; x < 120; x++) {
            EACH(cell(D_005CE970, x, y))
        }
    for (y = 0; y < 120; y++)
        for (x = 0; x < 120; x++) {
            EACH(cell(D_005DCA70, x, y))
        }
    EACH(&D_003FAF60)
    *limit = opt;
    *skipped = dropped;
    return out - start;
}
