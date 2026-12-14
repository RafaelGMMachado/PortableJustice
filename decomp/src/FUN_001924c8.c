struct Cam { char pad[0x28]; int f28; int f2c; int w; int h; };
extern struct Cam *D_003F7368;

int FUN_001924c8(float *p, int *ox, int *oy)
{
    int i, m;
    *ox = (int)(p[0] * 0.041666668f - (float)D_003F7368->f28 + 0.5f);
    *oy = (int)(p[1] * 0.041666668f - (float)D_003F7368->f2c + 0.5f);
    i = *ox + *oy * D_003F7368->w;
    if (i < 0) {
        i = 0;
    } else {
        m = D_003F7368->w * D_003F7368->h;
        i = (i >= m) ? m - 1 : i;
    }
    return i;
}
