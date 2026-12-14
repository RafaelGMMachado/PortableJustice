/* FUN_00167508: construtor que concatena dois caminhos de pontos (hipótese). Com `skip`, o
   primeiro ponto de `b` é descartado por repetir o último de `a`. */
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    V3 pos;
    char pad0C[0x3C - 0x0C];
    s32 index; /* 0x3C */
} Point;

typedef struct Path {
    s32 f0;
    s32 count; /* 0x04 */
    s32 f8;
    s32 fC;
    s32 f10;
    Point *points; /* 0x14 */
} Path;

extern char D_003CE8B0[];
extern void *FUN_0017b478(s32 size, const char *tag);
extern void FUN_001676d8(Path *);

Path *FUN_00167508(Path *self, Path *a, Path *b, s32 skip)
{
    s32 i;

    self->f0 = a->f0;
    if (skip) self->f8 = 1; else self->f8 = a->f8;
    self->fC = a->fC;
    { s32 n = skip + 1; self->count = a->count + b->count - n; }
    self->points = FUN_0017b478(self->count * sizeof(Point), D_003CE8B0);
    for (i = 0; i < a->count - 1; i++) {
        self->points[i].index = i;
        self->points[self->points[i].index].pos = a->points[i].pos;
    }
    for (i = 0; i < b->count - skip; i++) {
        { s32 k = i - 1; self->points[i].index = a->count + k; }
        self->points[self->points[i].index].pos = b->points[i].pos;
    }
    FUN_001676d8(self);
    return self;
}
