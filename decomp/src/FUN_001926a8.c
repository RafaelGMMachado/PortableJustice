struct V { float x, y; };
extern void *FUN_001924c8(struct V *, int *, int *);
#ifdef __mips__
extern void FUN_00192620(void *, int, int);
#define RETURN  /* o valor de FUN_00192620 fica no registrador de retorno */
void
#else
extern int FUN_00192620(void *, unsigned short, int);
#define RETURN return
int
#endif
FUN_001926a8(float *p, unsigned short a, int b)
{
    struct V v;
    int x, y;
    v.x = p[0];
    v.y = p[1];
    x = 0;
    y = 0;
    RETURN FUN_00192620(FUN_001924c8(&v, &x, &y), a, b);
}
