/* Calls FUN_0010ed00 and sets a flag. */
extern void FUN_0010ed00(int, int, char *, char *, char *, char *);
extern int D_003F6EC4;

void FUN_00160d30(int x, int y, char *name, char *goals, char *banned, char *cut)
{
    FUN_0010ed00(x, y, name, goals, banned, cut);
    D_003F6EC4 = 1;
}
