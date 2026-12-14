typedef struct V { short d; short i; void *(*f)(); } V;
typedef struct O {
    char pad0[0xC];
    char buf[0x100];
    char b10c;
    char pad1;
    short s10e;
    char pad2[0x64C - 0x110];
    V *vt;
} O;
extern void FUN_003756a0(char *, int, int);
extern int FUN_001aea70(char *);
extern void FUN_00380ec0(int, char *, int);
extern char D_003CF9B0[];

void FUN_0016b8c8(O *o, int x)
{
    int r;
    FUN_003756a0(o->buf, x, 0x100);
    o->b10c = 0;
    r = FUN_001aea70(o->buf);
    if (r == 0) {
        FUN_00380ec0(0x800, D_003CF9B0, x);
        o->s10e = 0;
    } else {
        o->vt[9].f((char *)o + o->vt[9].d, r);
    }
}
