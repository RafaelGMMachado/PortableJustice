struct VT { char p[8]; short d; short i; char *(*fn)(char *); };
extern char *FUN_0025a298(char *);

char *FUN_002ba908(char *o)
{
    char *r = o + 8;
    if (*(int *)(o + 0x14) == 0) {
        char *v = FUN_0025a298(o + 4);
        struct VT *vt = *(struct VT **)v;
        r = vt->fn(v + vt->d);
    }
    return r;
}
