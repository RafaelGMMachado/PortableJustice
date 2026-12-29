#include "../include/function_names.h"
typedef struct Node { char *str; struct Node *next; } Node;
extern void lib_memset(char *p, int v, int n);
extern void lib_strcpy(char *dst, char *src);
extern void FUN_0017c808(char *p);
extern void FUN_0017c7e8(Node *n);
extern char D_003FA820[];

char *FUN_0033f840(Node **list, char *buf)
{
    Node *n = *list;
    if (n) {
        *list = n->next;
        if (n->str) {
            lib_memset(buf, 0, 0x80);
            lib_strcpy(buf, n->str);
            if (n->str)
                FUN_0017c808(n->str);
            FUN_0017c7e8(n);
            return buf;
        }
        FUN_0017c7e8(n);
    }
    return D_003FA820;
}
