#include "../include/function_names.h"
struct P { char p[0x1B4]; int f; };
struct O { struct P *p; };
extern void list_free_all(void *);

void PlayerStateJumping_v2(struct O *o)
{
    list_free_all((char *)o->p + 0x1B4);
}
