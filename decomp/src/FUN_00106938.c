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

static inline void clearB(void **pb)
{
    if (*pb != 0) {
        ((Slot *)*pb)->f = 0;
        *pb = 0;
    }
}

/* Endereço do campo b do slot n, a partir de &s[0].b (o original soma 12 ao objeto antes do índice). */
static inline void **atb(Slot *arr, int n) { return &arr[n].a; }

Slot *FUN_00106938(Ctr *o, Res *r, int mask, float x, float y)
{
    int n;
    Slot *s;
    float fx;
    float fy;
    if (r == 0) return 0;
    n = o->n;
    if (n >= o->max) {
        n -= 1;
        clearB(atb((Slot *)&o->s[0].b, n));
    }
    s = &o->s[n];
    o->n = n + 1;
    o->flags = o->flags | mask;
    s->a = r;
    s->g = 0;
    s->i = 0;
    clearB(&s->b);
    s->h = mask;
    s->c = 0;
    if (x < 0.016666668f) fx = 1.0f; else fx = 1.0f / (x * 60.0f);
    s->d = fx;
    if (y < 0.016666668f) fy = 1.0f; else fy = 1.0f / (y * 60.0f);
    s->f = -fy;
    s->e = (float)r->cnt * 0.016666668f * 60.0f * fy;
    return s;
}
