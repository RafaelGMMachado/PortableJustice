extern float FUN_00142c98(int);
extern float FUN_00142d50(int);
struct Vec3 { float x, y, z; };
extern void FUN_0017e1f0(int, int, int, struct Vec3 *, struct Vec3 *);

void FUN_0017e2c0(int a0, struct Vec3 *p, short angle, int a3, int t0, struct Vec3 *o1, struct Vec3 *o2, float k)
{
    struct Vec3 t = *p;
    int a = angle - 0x4000;
    float c;
    float s;
    FUN_0017e1f0(a0, a3, t0, o1, o2);
    c = FUN_00142c98(a);
    s = FUN_00142d50(a);
    if (o1 != 0) {
        float x = -(o1->x * k);
        float y = o1->y * k;
        float z = o1->z * k;
        float yc = y * c;
        float ys = y * s;
        float xs = x * s;
        float xc = x * c;
        o1->z = z + t.z;
        o1->y = (xs - yc) + t.y;
        o1->x = (xc + ys) + t.x;
    }
    if (o2 != 0) {
        float x = -o2->x;
        float y = o2->y;
        float yc = y * c;
        float ys = y * s;
        float xs = x * s;
        float xc = x * c;
        o2->y = xs - yc;
        o2->x = xc + ys;
    }
}
