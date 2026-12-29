/* StandardEffects: poe um efeito na lista se todos os atuais aceitarem. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; s32 (*fn)(void *, void *); } VEnt;
typedef struct Effect {
    s32 f0;
    void *target;   /* 0x04: handle */
    VEnt *vt;       /* 0x08 */
} Effect;
typedef struct Node { char pad[0xC]; Effect *obj; } Node;
typedef struct Iter { s32 f0; Node *cur; char pad[0x18]; } Iter;

#ifdef __mips__
extern void FUN_00174ce0(Iter *, void *, s32);
#else
extern void FUN_00174ce0(Iter *, void *, long long);
#endif
extern void FUN_00174dc8(Iter *);
extern void FUN_00174d78(Iter *, s32);
extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00181ce8(void *);
extern void list_free_all(void *);
extern void FUN_00174bc8(void *, void *, void *);

s32 StandardEffects_v2(char *self, Effect *fx)
{
    Iter it;
    Node *n;
    void *o;

    FUN_00174ce0(&it, self + 4, 0);
    for (n = it.cur; n; n = it.cur) {
        Effect *other = n->obj;

        if (other) {
            VEnt *e = &fx->vt[6];

            if (!e->fn((char *)fx + e->delta, other)) {
                FUN_00174d78(&it, 2);
                return 0;
            }
        }
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
    o = handle_target(&fx->target);
    if ((actor_get_flags(o) & 0x80) && !(actor_get_flags(o) & 0x8000) && !(actor_get_flags(o) & 0x200000))
        FUN_00181ce8(handle_target(&fx->target));
    list_free_all(fx);
    FUN_00174bc8(self + 4, fx, fx);
    return 1;
}
