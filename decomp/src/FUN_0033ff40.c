#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node {
    void *key;
    char *str;
    struct Node *next;
} Node;

extern Node *FUN_0033fe38(Node **list, void *key, const char *str);
extern Node *FUN_0033fee0(Node **list, void *key);
extern u32 lib_strlen(const char *s);
extern void FUN_0017c808(void *p);
extern void *FUN_0017c7a0(u32 size);
extern void lib_strcpy(char *dst, const char *src);

void FUN_0033ff40(Node **list, void *key, const char *str) {
    Node *node;
    Node *p;
    Node *n;
    u32 len;

    if (*list == 0) {
        *list = FUN_0033fe38(list, key, str);
        return;
    }
    node = FUN_0033fee0(list, key);
    if (node) {
        len = lib_strlen(str);
        if (node->str == 0 || lib_strlen(node->str) < len) {
            if (node->str) {
                FUN_0017c808(node->str);
            }
            node->str = FUN_0017c7a0(len + 1);
        }
        lib_strcpy(node->str, str);
    } else {
        n = FUN_0033fe38(list, key, str);
        if (n) {
            p = *list;
            while (p->next) {
                p = p->next;
            }
            p->next = n;
        }
    }
}
