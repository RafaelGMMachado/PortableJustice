/* Usa o callback quando há um; senão monta o nome no buffer e informa se ele existe. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Name {
    s32 f0;
    s32 hash;
} Name;

typedef struct Self {
    char pad0[0x14];
    Name name;
    char pad1c[0x20 - 0x1C];
    void (*cb)(void *, void *);
} Self;

typedef struct Msg {
    char pad0[8];
    s32 ref;
    char *suffix;
} Msg;

extern char *FUN_00253da0(void *);
extern void FUN_0019d108(Name *, char *);
extern void *handle_target(s32 *);
extern s32 FUN_0019d150(Name *);

s32 StandardScripting_v7(Self *self, void *who, Msg *msg)
{
    Name *n;

    if (self->cb != 0) {
        self->cb(who, msg);
        return 0;
    }
    n = &self->name;
    if (n->hash == 0x7FFFFFFF) {
        return 0;
    }
    FUN_0019d108(n, FUN_00253da0(who));
    FUN_0019d108(n, FUN_00253da0(handle_target(&msg->ref)));
    FUN_0019d108(n, msg->suffix);
    return FUN_0019d150(n) != 0;
}
