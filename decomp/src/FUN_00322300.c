/* Copies the 12-byte vector *v to a local and forwards it with the short arg (sign-extended) to FUN_00322348. */
struct V { int a; int b; int c; };
extern void FUN_00322348(struct V *, int, int, int, int, int, int, int);

void FUN_00322300(struct V *v, short s, int a2, int a3, int a4, int a5)
{
    struct V t = *v;

    FUN_00322348(&t, s, a2, a3, a4, 1, a5, 0);
}
