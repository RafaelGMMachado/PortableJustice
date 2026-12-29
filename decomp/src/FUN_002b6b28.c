struct V2 { float x; float y; } __attribute__((packed, aligned(4)));
struct P { int a, b; };
struct O { char pad[8]; struct P p[16]; char pad2[0x88 - 8 - 16 * 8]; unsigned char b88; };

struct V2 *FUN_002b6b28(struct V2 *out, struct O *o)
{
    struct V2 r;
    int i = o->b88 + 1;

    r.x = -1.0f;
    r.y = -1.0f;
    if (i < 0x10) {
        r.x = o->p[i].a;
        r.y = o->p[o->b88 + 1].b;
    }
    *out = r;
    return out;
}
