struct Vec3 { float x, y, z; };
struct M { float a[9]; struct Vec3 t; };

void FUN_00141f40(struct M *m, struct M *src, struct Vec3 *p)
{
    struct Vec3 t = *p;
    m->a[0] = src->a[0]; m->a[1] = src->a[1]; m->a[2] = src->a[2];
    m->a[3] = src->a[3]; m->a[4] = src->a[4]; m->a[5] = src->a[5];
    m->a[6] = src->a[6]; m->a[7] = src->a[7];
    m->a[8] = src->a[8];
    m->t.x = t.x; m->t.y = t.y; m->t.z = t.z;
}
