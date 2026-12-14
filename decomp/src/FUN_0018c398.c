typedef struct V {
    int x;
    int y;
    int z;
} V;
typedef struct E {
    V a;
    V b;
    unsigned char c[8];
    float f;
} E;
extern E D_005EFD00[];
extern int D_003FAFAC;
extern char D_003D1EE8[];
extern char D_003D1EC8[];
extern void FUN_00380ec0(int a, char *b, char *c, int d);

void FUN_0018c398(V a, V b, float f, unsigned char c0, unsigned char c1, unsigned char c2, unsigned char c3, unsigned char c4, unsigned char c5, unsigned char c6, unsigned char c7)
{
    E *e;
    if (D_003FAFAC == 0x200) {
        FUN_00380ec0(2, D_003D1EE8, D_003D1EC8, 0x7A5);
        return;
    }
    e = D_005EFD00 + D_003FAFAC;
    D_003FAFAC = D_003FAFAC + 1;
    e->a = a;
    e->b = b;
    e->c[0] = c0;
    e->c[1] = c1;
    e->c[2] = c2;
    e->c[3] = c3;
    e->c[4] = c4;
    e->c[5] = c5;
    e->c[6] = c6;
    e->c[7] = c7;
    e->f = f;
}
