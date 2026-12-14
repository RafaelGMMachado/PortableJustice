typedef struct Ent { char name[0x10]; int a; int b; char pad[8]; } Ent;
typedef struct Tbl { Ent e[1000]; int n; } Tbl;
extern Tbl *D_003F7BB4;
extern char D_003F7BC8[];
extern unsigned char D_003F5A81[];
extern void FUN_00375cc8(char *, char *, int);
extern int FUN_00374f74(char *, Ent *);
asm(".extern D_003F7BB4, 4");

int FUN_00176280(int arg, int *outa, int *outb)
{
    char buf[0x50];
    char *p;
    int i;
    FUN_00375cc8(buf, D_003F7BC8, arg);
    if (buf[0] != 0) {
        p = buf;
        do {
            int c = *p;
            int u = c - 0x20;
            int r = c;
            if (D_003F5A81[c] & 2) {
                r = u;
            }
            *p = r;
            p++;
        } while (*p != 0);
    }
    i = 0;
    while (i < D_003F7BB4->n) {
        if (FUN_00374f74(buf, &D_003F7BB4->e[i]) == 0) {
            break;
        }
        i++;
    }
    if (i == D_003F7BB4->n) {
        return 0;
    }
    if (outa != 0) {
        *outa = D_003F7BB4->e[i].a;
    }
    if (outb != 0) {
        *outb = D_003F7BB4->e[i].b;
    }
    return 1;
}
