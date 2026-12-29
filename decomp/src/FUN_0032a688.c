struct M { float f0, f4, f8, fC, f10, f14; };
struct C { float f0, f4, f8, fC, f10, f14, f18, f1C; };
struct E {
    int id;
    struct M m;
    struct C c;
    int pad3C;
    int next;
};

struct P { struct E *cur; };
extern struct P D_003FC014;
extern int D_003FC018;
extern int D_003FC01C;
extern void FUN_003297d0(struct M *d, struct M *s);
extern void FUN_00327dd0(struct C *d, struct C *s);

void FUN_0032a688(int id, int next, struct M *m, struct C *c)
{
    char tmp[16];

    D_003FC014.cur->next = next;
    (++D_003FC014.cur)->id = id;
    if (m) {
        FUN_003297d0(&D_003FC014.cur->m, m);
    }
    if (c) {
        FUN_00327dd0(&D_003FC014.cur->c, c);
    }
    D_003FC018 = 0;
    D_003FC01C = -1;
}
