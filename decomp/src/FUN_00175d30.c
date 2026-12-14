typedef struct E { char *name; int a; int b; } E;
typedef struct T { unsigned short n; short pad; E e[1]; } T;
extern char *FUN_00378e68(char *, int);
extern int FUN_00374f74(char *, char *);

E *FUN_00175d30(T *t, char *key, int skip)
{
    int i;
    int n = t->n;
    E *e = t->e;
    char *p;
    for (i = 0; i < n; i++) {
        p = FUN_00378e68(e[i].name, 0x2E);
        if (p != 0 && FUN_00374f74(key, p + 1) == 0 && --skip == -1)
            break;
    }
    if (i == n) return 0;
    return &e[i];
}
