typedef struct V3 { float x, y, z; } V3;
extern float *FUN_001427d0(V3 *, float *, V3 *);

/* out = inverse of the 3x4 matrix m (transposed 3x3 part, translation = -(R^T * t)). */
float *FUN_00142708(float *out, float *m)
{
    V3 neg;
    V3 t;
    t.x = 0.0f;
    out[0] = m[0];
    t.y = 0.0f;
    t.z = 0.0f;
    out[1] = m[3];
    out[2] = m[6];
    out[3] = m[1];
    out[4] = m[4];
    out[5] = m[7];
    out[6] = m[2];
    out[7] = m[5];
    out[8] = m[8];
    neg.x = -m[9];
    neg.y = -m[10];
    neg.z = -m[11];
    FUN_001427d0(&t, out, &neg);
    out[9] = t.x;
    out[10] = t.y;
    out[11] = t.z;
    return out;
}
