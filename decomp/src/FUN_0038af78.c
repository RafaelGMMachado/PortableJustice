/* Construtor (hipótese): zera o elemento de +8, o ponteiro de +0x28 e o trio de +0x2C. Irmã da FUN_0038d0b8. */
typedef struct E { int a; int b; char p[0x14]; short c; char q[2]; } E;
typedef struct T { int a, b, c; } T;
typedef struct O { int x0; char x4; char x5; char pp[2]; E e[1]; int x28; T t; } O;

static inline void e_init(E *p) { p->a = 0; p->b = 0; p->c = 0; }
static inline void t_init(T *t) { t->a = 0; t->b = 0; t->c = 0; }

O *FUN_0038af78(O *o)
{
    o->x0 = 0;
    {
        E *p = o->e;
        int n = 1 - 1;

        do {
            e_init(p);
            n--;
            p++;
        } while (n != -1);
    }
    o->x28 = 0;
    o->x5 = 1;
    t_init(&o->t);
    return o;
}
