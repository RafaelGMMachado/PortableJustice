/* Construtor da curva: zera os membros, aplica os limites pelos setters e aloca as amostras. */
typedef struct { float x, y, z; } V3;
typedef struct { float x, y, z, w, t; } Quat;
typedef struct {
    int count;
    float f4, f8, fc, f10;
    void *samples;
    V3 v18;
    float f24;
    Quat q28, q3c;
    V3 v50;
    float f5c, f60, f64, f68, f6c, f70;
    V3 v74;
} Curve;

extern void FUN_00197058(Curve *, float);
extern void FUN_00197080(Curve *, float);
extern void FUN_001970a8(Curve *, float);
extern void FUN_001970d0(Curve *, float);
extern void FUN_00196f30(Curve *, int count);

static inline void v3_zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }
static inline void quat_init(Quat *q) { q->x = 0; q->y = 0; q->z = 0; q->w = 1.0f; q->t = 0; }

Curve *FUN_00196dc0(Curve *self, int count, float a, float b, float c, float d)
{
    self->count = 0;
    self->f4 = 1.0f;
    self->f8 = 0;
    self->fc = 0;
    self->f10 = 0;
    self->samples = 0;
    v3_zero(&self->v18);
    self->f24 = 0;
    quat_init(&self->q28);
    quat_init(&self->q3c);
    v3_zero(&self->v50);
    self->f5c = 0;
    self->f60 = 0;
    self->f64 = 0;
    self->f68 = 0;
    self->f6c = 0;
    self->f70 = 0;
    v3_zero(&self->v74);
    FUN_00197058(self, a);
    FUN_00197080(self, b);
    FUN_001970a8(self, c);
    FUN_001970d0(self, d);
    FUN_00196f30(self, count);
    return self;
}
