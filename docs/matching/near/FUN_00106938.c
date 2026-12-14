typedef struct Slot {
    void *a;
    void *b;
    int c;
    float d;
    float e;
    float f;
    int g;
    short h;
    short i;
} Slot;

typedef struct Ctr {
    char pad[4];
    char n;
    char max;
    unsigned short flags;
    Slot s[1];
} Ctr;

typedef struct Res {
    char pad[4];
    int cnt;
} Res;

Slot *FUN_00106938(Ctr *o0, Res *r, int mask, float x, float y)
{
    int n;
    Slot *s;
    float fx;
    float fy;
    Ctr *o;
    if (r == 0) return 0;
    o = o0;
    n = o->n;
    if (n >= o->max) {
        void *t;
        n -= 1;
        s = (Slot *)((char *)o + 0xC + (n << 5));
        t = s->a;
        if (t != 0) {
            ((Slot *)t)->f = 0;
            s->a = 0;
        }
    }
    o->n = n + 1;
    o->flags = o->flags | mask;
    s = (Slot *)((char *)o + ((n << 5) + 8));
    s->a = r;
    {
        void *t = s->b;
        s->g = 0;
        s->i = 0;
        if (t != 0) {
            ((Slot *)t)->f = 0;
            s->b = 0;
        }
    }
    s->h = mask;
    s->c = 0;
    if (x < 0.016666668f) fx = 1.0f; else fx = 1.0f / (x * 60.0f);
    s->d = fx;
    if (y < 0.016666668f) fy = 1.0f; else fy = 1.0f / (y * 60.0f);
    s->f = -fy;
    s->e = (float)r->cnt * 0.016666668f * 60.0f * fy;
    return s;
}
