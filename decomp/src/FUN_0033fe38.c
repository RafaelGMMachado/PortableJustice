/* FUN_0033fe38: cria uma variavel (nome, valor) com copias das duas strings. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Var {
    char *name;
    char *value;
    struct Var *next;
} Var;

extern char D_003EF2F8[];
extern void *FUN_0017c778(s32 size);
extern char *FUN_0017c7a0(s32 size);
extern u32 lib_strlen(const char *s);
extern char *lib_strcpy(char *dst, const char *src);
extern void debug_print(s32 level, const char *fmt, ...);

Var *FUN_0033fe38(void *self, const char *name, const char *value)
{
    Var *v = FUN_0017c778(sizeof(Var));
    Var *r;

    if (!v) {
        debug_print(0x40000, D_003EF2F8);
        r = 0;
    } else {
        v->name = FUN_0017c7a0(lib_strlen(name) + 1);
        lib_strcpy(v->name, name);
        v->value = FUN_0017c7a0(lib_strlen(value) + 1);
        lib_strcpy(v->value, value);
        v->next = 0;
        r = v;
    }
    return r;
}
