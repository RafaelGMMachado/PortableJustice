#include "../include/function_names.h"
typedef struct E { char *name; int a; int b; } E;
typedef struct T { unsigned short n; short pad; E e[1]; } T;
extern char *lib_strrchr(char *, int);
extern int lib_strcmp(char *, char *);

E *FUN_00175d30(T *t, char *key, int skip)
{
    int i;
    int n = t->n;
    E *e = t->e;
    char *p;
    for (i = 0; i < n; i++) {
        p = lib_strrchr(e[i].name, 0x2E);
        if (p != 0 && lib_strcmp(key, p + 1) == 0 && --skip == -1)
            break;
    }
    if (i == n) return 0;
    return &e[i];
}
