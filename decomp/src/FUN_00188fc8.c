#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
struct Obj { char pad[0x50]; s64 f50; };

s64 actor_get_flags(struct Obj *o)
{
#ifndef __mips__
    if (!o)
        return 0; /* sem herói em campo (menu inicial): no console, o endereço 0x50 é legível e vale 0 */
#endif
    return o->f50;
}
