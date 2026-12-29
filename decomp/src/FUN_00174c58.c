struct N { struct N *next; void *owner; int f8; int fc; };
extern struct N *FUN_001748d8(void);
extern void FUN_00174928(void *list, struct N *n);

struct N *FUN_00174c58(void *list, struct N **head, int val)
{
    struct N *n = FUN_001748d8();
    n->fc = val;
    n->f8 = 0;
    if (head) {
        n->owner = head;
        n->next = *head;
        if (*head)
            (*head)->owner = n;
        *head = n;
    } else {
        FUN_00174928(list, n);
    }
    return n;
}
