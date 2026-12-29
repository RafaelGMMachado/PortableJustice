/* Raio 2D contra caixa orientada: tempo de entrada, normal e ponto da face atingida. */
typedef signed int s32; typedef float f32;

typedef struct { f32 x, y; } V2;
typedef struct { V2 min, max; } Box2;
typedef struct { V2 pos; V2 half; V2 axis[2]; } Obb2;
typedef struct { V2 pos; V2 dir; } Ray2;

static inline f32 v2_dot(const V2 *a, const V2 *b) { return a->x * b->x + a->y * b->y; }
static inline void v2_set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline void v2_sub(V2 *r, const V2 *a, const V2 *b) { v2_set(r, a->x - b->x, a->y - b->y); }
static inline void v2_add(V2 *r, const V2 *a, const V2 *b) { v2_set(r, a->x + b->x, a->y + b->y); }
static inline void v2_scale(V2 *r, const V2 *a, f32 s) { v2_set(r, a->x * s, a->y * s); }
static inline Box2 box_make(f32 x0, f32 y0, f32 x1, f32 y1) {
    Box2 r;
    r.min.x = x0;
    r.min.y = y0;
    r.max.x = x1;
    r.max.y = y1;
    return r;
}
static inline Box2 box_sym(const V2 *h) { Box2 b; b = box_make(-h->x, -h->y, h->x, h->y); return b; }
static inline void obb_local(V2 *out, const Obb2 *box, const V2 *v) {
    V2 r;
    v2_set(&r, v2_dot(&box->axis[0], v), v2_dot(&box->axis[1], v));
    *out = r;
}
static inline s32 box_contains(const Box2 *b, const V2 *p) {
    if (b->min.x - 0.00001f <= p->x && p->x <= b->max.x + 0.00001f &&
        b->min.y - 0.00001f <= p->y && p->y <= b->max.y + 0.00001f)
        return 1;
    return 0;
}
static inline f32 f_abs(f32 x) { return __builtin_fabsf(x); }
#ifdef __mips__
static inline f32 f_min(f32 a, f32 b) { f32 r; asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 f_min(f32 a, f32 b) { f32 r; r = b < a ? b : a; return r; }
#endif
static inline s32 pick_time(f32 a, f32 b, f32 *out) {
    if (a < 0.0f) {
        if (b < 0.0f)
            return 0;
        *out = b;
    } else if (b < 0.0f) {
        *out = a;
    } else {
        *out = f_min(a, b);
    }
    return 1;
}


static inline f32 box_edge(const Box2 *b, s32 i) { return ((const f32 *)b)[i]; }
static inline f32 *v2_elem(V2 *v, s32 k) { return (f32 *)v + k; }
static inline f32 obb_half(const Obb2 *b, s32 k) { const f32 *h = (const f32 *)b; h += k; return h[2]; }

s32 FUN_001457f8(Ray2 *ray, Obb2 *box, f32 *tOut, V2 *normalOut, V2 *pointOut) {
    V2 dir;
    V2 rel;
    f32 best;
    s32 i;
    s32 r;

    v2_set(&dir, v2_dot(&box->axis[0], &ray->dir), v2_dot(&box->axis[1], &ray->dir));
    v2_sub(&rel, &ray->pos, &box->pos);
    obb_local(&rel, box, &rel);
    {
    f32 tmin[2];
    Box2 bounds;
    bounds = box_sym(&box->half);
    {
    V2 pad; /* sem uso: o quadro do jogo tem este espaço antes de hit */
    f32 hit[4];
    V2 p;
    {
        f32 *tm = tmin;
        tm[0] = 1e9f;
        tm[1] = 1e9f;
    }
    for (i = 0; i < 4; i++) {
        s32 a = i / 2;
        s32 k = i % 2;
        f32 d = *v2_elem(&dir, k);
        f32 t;
        V2 step;

        if (f_abs(d) < 0.00001f)
            continue;
        {
            f32 o = *v2_elem(&rel, k);
            t = (box_edge(&bounds, i) - o) * (1.0f / d);
        }
        if (t < -0.000001f)
            continue;
        v2_scale(&step, &dir, t);
        v2_add(&p, &rel, &step);
        {
            s32 in = box_contains(&bounds, &p);
            in ^= 1;
            if (in)
                continue;
        }
        if (t < tmin[a])
            tmin[a] = t;
        hit[i] = t;
    }
    best = -1.0f;
    if (!pick_time(tmin[0], tmin[1], &best) || best == 1e9f)
        return 0;
    if (tOut)
        *tOut = best;
    if (normalOut || pointOut) {
        V2 normals[4];
        V2 *n = normals;
        s32 j;
        v2_set(&n[0], -1.0f, 0.0f);
        v2_set(&normals[1], 0.0f, -1.0f);
        v2_set(&normals[2], 1.0f, 0.0f);
        v2_set(&normals[3], 0.0f, 1.0f);
        for (j = 0; j < 4; j++) {
            if (hit[j] == best) {
                if (normalOut) {
                    normalOut->x = v2_dot(&box->axis[0], &normals[j]);
                    normalOut->y = v2_dot(&box->axis[1], &normals[j]);
                }
                if (pointOut) {
                    f32 sign = 1.0f;
                    V2 off;

                    if (j < 2)
                        sign = -1.0f;
                    v2_scale(&off, &box->axis[j % 2], sign * obb_half(box, j % 2));
                    v2_add(&p, &box->pos, &off);
                    *pointOut = p;
                }
                break;
            }
        }
    }
    r = 1;
    if (best > 1.0f)
        r = 0;
    return r;
    }
    }
}
