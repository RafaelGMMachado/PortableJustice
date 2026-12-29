typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Q { f32 x, y, z, w; } Q;
typedef struct Self {
    char p0[0x118];
    char m[0x70];
    Q q;            /* 0x188 */
} Self;

extern Q *FUN_00142ae0(Q *out, Q *a, Q *b);
extern void FUN_00142bb0(Q *q);
extern void FUN_00143ca0(void *m, Q *q);

static __inline__ void q_set(Q *q, f32 x, f32 y, f32 z, f32 w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void q_add(Q *a, Q *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
    a->w += b->w;
}

void FUN_00271370(Self *self, V3 *ang)
{
    V3 v = *ang;
    Q half;
    Q d;

    q_set(&d, 0.0f, 0.0f, 0.0f, 0.0f);
    q_set(&half, v.x * 0.5f, v.y * 0.5f, v.z * 0.5f, 0.0f);
    FUN_00142ae0(&d, &self->q, &half);
    self->q.x += d.x;
    self->q.y += d.y;
    self->q.z += d.z;
    self->q.w += d.w;
    FUN_00142bb0(&self->q);
    FUN_00143ca0(self->m, &self->q);
}
