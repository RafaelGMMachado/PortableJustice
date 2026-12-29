struct O { char pad[0x18]; int f18; int pad2[2]; int kind; };
/* Os estados 0 e 4 não leem &o->f18: o console o deixa em $a2 mesmo assim. */
#ifdef __mips__
extern void FUN_00197800(struct O *, void *, int *, float);
extern void FUN_00198a78(struct O *, void *, int *, float);
#define SHORT_STATE(f) f(o, a, &o->f18, t)
#else
extern void FUN_00197800(struct O *, void *, float);
extern void FUN_00198a78(struct O *, void *, float);
#define SHORT_STATE(f) f(o, a, t)
#endif
extern void FUN_00197850(struct O *, void *, int *, float);
extern void FUN_00197f90(struct O *, void *, int *, float);
extern void FUN_00198718(struct O *, void *, int *, float);
extern void FUN_00199288(struct O *, void *, int *, float);
extern void FUN_00199658(struct O *, void *, int *);

void FUN_00197358(struct O *o, void *a, float t)
{
    switch (o->kind) {
    case 0: SHORT_STATE(FUN_00197800); break;
    case 1: FUN_00197850(o, a, &o->f18, t); break;
    case 2: FUN_00197f90(o, a, &o->f18, t); break;
    case 3: FUN_00198718(o, a, &o->f18, t); break;
    case 4: SHORT_STATE(FUN_00198a78); break;
    case 5: FUN_00199288(o, a, &o->f18, t); break;
    case 6: FUN_00199658(o, a, &o->f18); break;
    }
}
