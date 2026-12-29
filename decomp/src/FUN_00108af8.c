/* FUN_00108af8 (PhProp): matriz 3x3 a partir do quaternio (transposta da FUN_00143ca0). Nomes sao hipoteses. */
typedef float f32;

typedef struct Q { f32 x, y, z, w; } Q;
typedef struct M3 { f32 m[9]; } M3;

void FUN_00108af8(M3 *out, Q *q) {
    f32 x, y, z, w, s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;

    x = q->x;
    y = q->y;
    z = q->z;
    w = q->w;
    s = 2.0f / (x * x + y * y + z * z + w * w);
    xs = x * s;
    ys = y * s;
    zs = z * s;
    wx = w * xs;
    wy = w * ys;
    wz = w * zs;
    xx = x * xs;
    xy = x * ys;
    xz = x * zs;
    yy = y * ys;
    yz = y * zs;
    zz = z * zs;
    out->m[0] = 1.0f - (yy + zz);
    out->m[3] = xy + wz;
    out->m[6] = xz - wy;
    out->m[1] = xy - wz;
    out->m[4] = 1.0f - (xx + zz);
    out->m[7] = yz + wx;
    out->m[2] = xz + wy;
    out->m[5] = yz - wx;
    out->m[8] = 1.0f - (xx + yy);
}
