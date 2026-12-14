typedef unsigned char u8;
struct O { u8 f0; char pad[7]; int f8; int fc; int *f10; };
extern int FUN_001f5ea8(struct O *, int);
extern void FUN_00380ec0(int, char *, int *, int, int);
extern char D_003DA2E0[];
extern int D_003DA358;
extern char D_003DA370[];
extern int D_003F736C;

int FUN_001f5ef0(struct O *o, int c, int *p, int v)
{
    u8 b = c;
    int *q;
    int r;
    if (FUN_001f5ea8(o, b) == 0) {
        if (p == 0)
            q = &D_003DA358;
        else
            q = p;
        FUN_00380ec0(0x1000, D_003DA2E0, q, b, D_003F736C);
        r = 0;
    } else {
        if (p == 0)
            q = &D_003DA358;
        else
            q = p;
        FUN_00380ec0(0x40, D_003DA370, q, b, D_003F736C);
        o->f0 = b;
        o->fc = v;
        o->f10 = p;
        o->f8 = D_003F736C;
        r = 1;
    }
    return r;
}
