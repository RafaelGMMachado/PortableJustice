#include "../include/function_names.h"
struct Ent { int a; int b; char s1[0x100]; char s2[0x100]; int c; };
struct O { char pad[0x60]; int cnt; char pad2[0x280]; struct Ent *slots[10]; };
struct G { char pad[0x1C]; int busy; };
extern struct G *D_003F7AE0;
extern struct Ent *FUN_0017c778(int);
extern void lib_strcpy(char *, char *);

void message_queue_add(struct O *o, int a, char *s2, char *s1, int c, int b)
{
    int i;
    struct Ent *e;
    char *d;
    if (D_003F7AE0->busy == 0) {
        for (i = 0; i < 10; i++) {
            if (o->slots[i] == 0) {
                e = FUN_0017c778(0x20C);
#ifdef __mips__
                asm("" : "=r"(d) : "0"(e->s1) : "memory");
#else
                d = e->s1;
#endif
                e->a = a;
                e->b = b;
                lib_strcpy(d, s1);
                lib_strcpy(e->s2, s2);
                o->slots[i] = e;
                e->c = c;
                o->cnt = o->cnt + 1;
                return;
            }
        }
    }
}
