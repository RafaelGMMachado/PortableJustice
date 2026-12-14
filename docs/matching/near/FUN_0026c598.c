struct O { char *vt; char pad[0x5C]; char a60[0x30]; char a90[0x14]; char aa4[0x18]; char abc[4]; };
extern int FUN_0017b3b0(struct O *);
extern int FUN_001887d0(struct O *, int);
extern int FUN_002b6c10(char *, int);
extern int FUN_002b7b78(char *, int);
extern int FUN_002bf3d8(char *, int);
extern int FUN_002bf9a0(char *, int);
extern char D_003BCDD0[];

void FUN_0026c598(struct O *o, int flags) {
    o->vt = D_003BCDD0;
    FUN_002bf9a0(o->abc, 2);
    FUN_002b6c10(o->aa4, 2);
    FUN_002b7b78(o->a90, 2);
    FUN_002bf3d8(o->a60, 2);
    FUN_001887d0(o, 0);
    if (flags & 1) {
        FUN_0017b3b0(o);
    }
}
