typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;
typedef struct I { s32 a, b; void *p; } I;
typedef struct N { I *item; char pad[0x44]; struct N *next; } N;
typedef struct L { N *head; } L;
void FUN_003350c0(void *);
void FUN_0032f6c0(L *arg0) {
    N *n = arg0->head;
    if (n) {
        do {
            void *p = n->item->p;
            if (p) FUN_003350c0(p);
            n = n->next;
        } while (n);
    }
}
