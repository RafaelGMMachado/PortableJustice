struct V { char p[0x28]; short d; short i; int (*fn)(void *, int); };
extern char *FUN_00380ef8(char *);
int FUN_0019d150(char *o)
{
    char *b = FUN_00380ef8(o);
    struct V *v = *(struct V **)b;
    return v->fn(b + v->d, *(int *)(o + 4));
}
