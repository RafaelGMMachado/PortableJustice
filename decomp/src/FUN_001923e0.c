struct M { char pad[0x28]; int x; int y; int w; };
struct V { float x, y; };
extern struct M *D_003F7368;

struct V *FUN_001923e0(struct V *o, int n)
{
    struct V v;
    int q = n / D_003F7368->w;
    int r = n % D_003F7368->w;
    int ox = D_003F7368->x;
    int oy = D_003F7368->y;
    v.x = (float)((r + ox) * 24);
    v.y = (float)((q + oy) * 24);
    *o = v;
    return o;
}
