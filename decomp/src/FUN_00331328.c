#include "../include/function_names.h"
struct O { char pad[0xC0]; char *name; };

extern void FUN_0017c808(void *p);
extern void *FUN_0017c7a0(int size);
extern int lib_strlen(const char *s);
extern void lib_strcpy(char *dst, const char *src);

void FUN_00331328(struct O *o, const char *name)
{
    if (name != 0) {
        if (o->name != 0) {
            FUN_0017c808(o->name);
        }
        o->name = FUN_0017c7a0(lib_strlen(name) + 1);
        lib_strcpy(o->name, name);
    }
}
