typedef struct {
    float a, b, c, d, tx, ty;
} Matrix;

extern Matrix *FUN_00329640(Matrix *self);

Matrix FUN_003296c0(Matrix *x, Matrix *y)
{
    Matrix r;

    FUN_00329640(&r);
    r.a = y->a * x->a + y->b * x->c;
    r.b = y->a * x->b + y->b * x->d;
    r.c = y->c * x->a + y->d * x->c;
    r.d = y->c * x->b + y->d * x->d;
    r.tx = y->tx * x->a + y->ty * x->c + x->tx;
    r.ty = y->tx * x->b + y->ty * x->d + x->ty;
    return r;
}
