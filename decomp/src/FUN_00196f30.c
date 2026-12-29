/* Muda o número de amostras (2 a 256) da curva: reamostra as que existem e troca o vetor. */
typedef struct { float x, y, z; } V3;
typedef struct { V3 pos, dir; } Sample;
typedef struct {
    int count;
    float radius, speed, accel, unk10;
    Sample *samples;
} Curve;

extern Sample *FUN_00199e90(Curve *, int count);
extern void FUN_00199f00(Curve *, Sample **);
extern void FUN_001970f8(Sample *out, Curve *, float t);

static inline int *min_ref(int *a, int *b) { return *b < *a ? b : a; }
static inline int *max_ref(int *a, int *b) { return *a < *b ? b : a; }

void FUN_00196f30(Curve *self, int count)
{
    int hi = 0x100;
    int lo = 2;
    int n = *max_ref(&lo, min_ref(&count, &hi));
    Sample *samples = FUN_00199e90(self, n);
    int i;

    if (self->count > 0) {
        for (i = 0; i < n; i++) {
            Sample tmp;
            Sample *dst = &samples[i];

            FUN_001970f8(&tmp, self, (float)i / ((float)n - 1.0f));
            *dst = tmp;
        }
    }
    FUN_00199f00(self, &self->samples);
    self->count = n;
    self->samples = samples;
}
