#include "../include/function_names.h"
extern void FUN_00174ae0(int *);

void list_free_all(int **head)
{
    int *n = *head;
    int *cur;

    while (n) {
        cur = n;
        n = (int *)*n;
        FUN_00174ae0(cur);
    }
}
