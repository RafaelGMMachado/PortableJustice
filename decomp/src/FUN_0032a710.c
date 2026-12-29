struct M { float v[6]; };
struct C { float v[8]; };
struct Entry { int u0; struct M m; struct C c; int u3C; int u40; };

extern struct Entry *D_003FC014;
extern int D_003FC018;
extern int D_003FC01C;

extern void FUN_003297d0(struct M *d, struct M *s);
extern void FUN_00327dd0(struct C *d, struct C *s);

void FUN_0032a710(void *self, struct M *m, struct C *c)
{
    char unused[16];

    D_003FC014--;
    if (m != 0) {
        FUN_003297d0(m, &D_003FC014->m);
    }
    if (c != 0) {
        FUN_00327dd0(c, &D_003FC014->c);
    }
    D_003FC018 = 0;
    D_003FC01C = -1;
}
