#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Ent { char name[0x20]; s32 value; } Ent;

extern char *FUN_0019d4f0(s32, s32 *);
extern void lib_memset(Ent *, s32, s32);
extern char * lib_strcpy(char *, char *);

s32 FUN_0019d588(char *out)
{
    char *start = out; Ent *e = (Ent *)out;
    s32 value;
    s32 i = 0;
    char *name;

    goto test;
    do {
        i++;
test:
        name = FUN_0019d4f0(i, &value);
        if (name == 0) break;
        lib_strcpy(e->name, name);
        out += sizeof(Ent);
        e->value = value;
        e++;
    } while (1);
    lib_memset(e, 0, sizeof(Ent));
    out += sizeof(Ent);
    do { return out - start; } while (0);
}
