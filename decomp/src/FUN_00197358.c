struct O { char pad[0x18]; int f18; int pad2[2]; int kind; };
extern void FUN_00197800(struct O *, int, int *);
extern void FUN_00197850(struct O *, int, int *);
extern void FUN_00197f90(struct O *, int, int *);
extern void FUN_00198718(struct O *, int, int *);
extern void FUN_00198a78(struct O *, int, int *);
extern void FUN_00199288(struct O *, int, int *);
extern void FUN_00199658(struct O *, int, int *);

void FUN_00197358(struct O *o, int a)
{
    switch (o->kind) {
    case 0: FUN_00197800(o, a, &o->f18); break;
    case 1: FUN_00197850(o, a, &o->f18); break;
    case 2: FUN_00197f90(o, a, &o->f18); break;
    case 3: FUN_00198718(o, a, &o->f18); break;
    case 4: FUN_00198a78(o, a, &o->f18); break;
    case 5: FUN_00199288(o, a, &o->f18); break;
    case 6: FUN_00199658(o, a, &o->f18); break;
    }
}
