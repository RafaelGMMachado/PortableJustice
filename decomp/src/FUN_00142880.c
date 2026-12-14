typedef struct V3 { float x, y, z; } V3;

static inline void v3_clear(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* out = m * v (3x3 part of a 3x4 matrix, column-vector convention); returns out. */
float *FUN_00142880(float *out, float *m, V3 *in)
{
    V3 v;
    v3_clear(&v);
    v = *in;
    out[0] = m[0] * v.x + m[1] * v.y + m[2] * v.z;
    out[1] = m[3] * v.x + m[4] * v.y + m[5] * v.z;
    out[2] = m[6] * v.x + m[7] * v.y + m[8] * v.z;
    return out;
}
