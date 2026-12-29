struct N { int a; int b; };
#ifdef __mips__
extern struct N *FUN_0033fee0(void);
int FUN_00340050(void)
{
    struct N *n = FUN_0033fee0();
#else
/* No console, os dois argumentos passam direto nos registradores. */
extern struct N *FUN_0033fee0(void *list, const char *name);
int FUN_00340050(void *list, const char *name)
{
    struct N *n = FUN_0033fee0(list, name);
#endif
    if (n)
        return n->b;
    return 0;
}
