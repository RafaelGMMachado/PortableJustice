/* Célula da grade (FUN_001924c8) do ponto pos deslocado meia célula nos quadros ímpares de t (células de 24). */
typedef struct { float x, y; } V2;
typedef struct { float x, y, z; } V3;

extern int FUN_001924c8(V2 *p, int *ox, int *oy);

static inline void v3_set(V3 *v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
static inline void v2_set(V2 *v, float x, float y) { v->x = x; v->y = y; }
static inline void v3_scale(V3 *v, float s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add(V3 *o, V3 *a, V3 *b) { v3_set(o, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline float half_offset(int frame)
{
    float r = 0.0f;

    if (!((frame + 1) & 1))
        r = 0.5f;
    return r;
}

int FUN_00192570(float t, V3 *pos, int *ox, int *oy)
{
    float k;
    V3 off;
    V3 tmp;
    V2 p;

    k = half_offset((int)((t + t + 0.0f) / 24.0f));
    v2_set((V2 *)&tmp, 24.0f, 24.0f);
    v3_set(&off, tmp.x, tmp.y, 0.0f);
    v3_scale(&off, k);
    v3_add(&tmp, pos, &off);
    v2_set(&p, tmp.x, tmp.y);
    return FUN_001924c8(&p, ox, oy);
}
