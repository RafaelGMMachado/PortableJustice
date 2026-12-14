struct V { char p[0xD0]; short d; char q[2]; void (*fn)(void *, int, int); };
extern void FUN_002bfe98(void *);

void FUN_0027cb18(char *o)
{
    struct V *v;
    FUN_002bfe98(o + 0xA8);
    v = *(struct V **)o;
    v->fn(o + v->d, 1, 0);
}
