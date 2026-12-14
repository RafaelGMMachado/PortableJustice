struct VT { char p[0x10]; short d; short i; void (*fn)(char *, char *); };

void FUN_002f9a90(char *o)
{
    struct VT *vt = *(struct VT **)o;
    vt->fn(o + vt->d, o + 0x64);
    *(unsigned short *)(o + 0x5C) -= 0x222;
}
