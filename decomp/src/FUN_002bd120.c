struct E { char pad[8]; char *vt; };
extern char D_003C32B8[];
extern char D_003B57D8[];
extern void FUN_0019d090(struct E *, int);
extern void FUN_002ba340(char *, int);
extern void FUN_0017c7e8(char *);

void FUN_002bd120(char *self, int flags)
{
    struct E *e;
    *(char **)self = D_003C32B8;
    e = (struct E *)(self + 0x40);
    e->vt = D_003B57D8;
    FUN_0019d090(e, 2);
    e = (struct E *)(self + 0x2C);
    e->vt = D_003B57D8;
    FUN_0019d090(e, 2);
    FUN_002ba340(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
