#include "../include/function_names.h"
typedef struct Node { char *str; struct Node *next; } Node;
extern Node *FUN_0017c778(int n);
extern char *FUN_0017c7a0(int n);
extern void lib_strcpy(char *dst, char *src);
extern int lib_strlen(char *s);

int FUN_0033f7b0(Node **list, char *s)
{
    Node *n = FUN_0017c778(8);
    char *p;
    Node *q;
    if (s && *s) {
        p = FUN_0017c7a0(lib_strlen(s) + 1);
        n->str = p;
        lib_strcpy(p, s);
    } else {
        n->str = 0;
    }
    q = *list;
    *list = n;
    n->next = q;
    return 1;
}
