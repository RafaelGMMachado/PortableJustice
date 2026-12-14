extern char D_003BEC68[];
extern void FUN_0027e0d8(void *);

char *FUN_002920e8(char *o)
{
    float *p;
    FUN_0027e0d8(o);
    p = *(float **)(o + 4);
    *(char **)(o + 0x10) = D_003BEC68;
    *p = 500.0f;
    return o;
}
