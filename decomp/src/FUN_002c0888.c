#include "../include/function_names.h"
typedef int s32;
typedef int s64 __attribute__((mode(DI)));
typedef struct Obj { char pad[0x334]; char list[1]; } Obj;
extern s32 StandardSlave_v10(void *);
extern s32 StandardSlave_v9(void *);
extern void *StandardSlave_v6(void *);
extern void *handle_target(void *);
extern s64 actor_get_flags(void *);

s32 ScriptActor_v25(Obj *self, void *other)
{
    void *list = self->list;
    s64 m;

    if (StandardSlave_v10(list) || StandardSlave_v9(list)) {
        m = actor_get_flags(other);
        m &= actor_get_flags(handle_target(StandardSlave_v6(list)));
        m &= ((s64)0xF000 << 21);
        if (m)
            return 1;
    }
    return 0;
}
