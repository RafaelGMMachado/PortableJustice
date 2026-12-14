/* Construtor da matriz 2x3 (SWF): identidade. */
typedef float f32;

typedef struct {
    f32 a, b, c, d, tx, ty;
} Matrix;

Matrix *FUN_00329640(Matrix *self)
{
    self->a = 1.0f;
    self->b = self->c = 0.0f;
    self->d = 1.0f;
    self->tx = self->ty = 0.0f;
    return self;
}
