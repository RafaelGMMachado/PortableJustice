typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;
typedef struct N { void *child; s32 pad[2]; struct N *next; } N;
typedef struct T { char pad[0x88]; N *list; } T;
void FUN_003285b0(void *);
void FUN_003312e0(T *arg0) {
    N *n;
    N *t;
    FUN_003285b0(arg0);
    t = arg0->list;
    if (t) {
        n = t;
        do {
            FUN_003312e0((T *)n->child);
            n = n->next;
        } while (n);
    }
}
