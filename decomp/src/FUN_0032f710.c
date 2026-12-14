asm(".extern D_003FA19C, 4");

typedef struct Info {
    char pad0[0xC];
    void *obj;
} Info;

typedef struct Node {
    Info *info;
    char pad4[0x44];
    struct Node *next;
} Node;

extern int D_003FA19C;
extern int D_003FA21C;
extern int D_003FA220;
extern void FUN_00331928(void *);
extern void FUN_003322e0(void *, int, int);

void FUN_0032f710(Node **list, unsigned short a1, int a2)
{
    Node *n;

    D_003FA21C = 0;
    D_003FA220 = 0;
    D_003FA19C = 0;
    for (n = *list; n != 0; n = n->next) {
        FUN_00331928(n->info->obj);
        FUN_003322e0(n->info->obj, a1, a2);
    }
}
