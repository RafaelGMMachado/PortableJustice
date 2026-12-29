struct C {
    float f0, f4, f8, fC, f10, f14, f18, f1C;
    int f20;
};

extern struct C *FUN_00327c50(struct C *o);

struct C FUN_00327cc0(struct C *a, struct C *b)
{
    struct C r;

    FUN_00327c50(&r);
    r.fC = a->fC * b->fC;
    r.f0 = a->f0 * b->f0;
    r.f4 = a->f4 * b->f4;
    r.f8 = a->f8 * b->f8;
    r.f1C = a->f1C + b->f1C;
    r.f10 = a->f10 + b->f10;
    r.f14 = a->f14 + b->f14;
    r.f18 = a->f18 + b->f18;
    return r;
}
