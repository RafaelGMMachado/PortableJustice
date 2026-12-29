#include "../include/function_names.h"
struct vent { short delta; short index; char *(*fn)(void *, char *, int); };
extern char *D_003F7540;
extern char D_003D0070[];
extern void gads_manager_create(void);
extern void string_key_make(char *, char *);

char *FUN_00171a88(int a)
{
    char buf[0x10];
    char *o;
    struct vent *v;

    if (D_003F7540 == 0)
        gads_manager_create();
    o = D_003F7540;
    v = (struct vent *)(*(char **)o + 0xC0);
    {
        char *self = o + v->delta;
        string_key_make(buf, D_003D0070);
        return v->fn(self, buf, a);
    }
}
