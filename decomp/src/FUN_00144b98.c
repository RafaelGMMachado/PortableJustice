/* Colisão 2D entre duas caixas orientadas (com raio); devolve o vetor de empurrão em out. */
#include "../include/function_names.h"
typedef signed int s32; typedef float f32;

typedef struct { f32 x, y; } V2;
typedef struct { V2 min, max; } Box2;
typedef struct { V2 pos; f32 hx, hy; V2 axis[2]; f32 r; } Obb;
typedef struct { V2 p; f32 r; } Circ;

s32 FUN_00144a68(Circ *, Circ *, V2 *);
void lib_memset(void *, s32, s32);

static inline f32 v2_dot(const V2 *a, const V2 *b) { return a->x * b->x + a->y * b->y; }
static inline void v2_set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline void v2_sub(V2 *r, const V2 *a, const V2 *b) { v2_set(r, a->x - b->x, a->y - b->y); }
static inline void v2_add(V2 *r, const V2 *a, const V2 *b) { v2_set(r, a->x + b->x, a->y + b->y); }
static inline void v2_scale(V2 *r, const V2 *a, f32 s) { v2_set(r, a->x * s, a->y * s); }
static inline void loc(V2 *r, const Obb *box, const V2 *v) { v2_set(r, v2_dot(&box->axis[0], v), v2_dot(&box->axis[1], v)); }
static inline void wld(V2 *r, const Obb *b, const V2 *v) { v2_set(r, b->axis[0].x * v->x + b->axis[1].x * v->y, b->axis[0].y * v->x + b->axis[1].y * v->y); }
static inline void loc_scale(V2 *r, V2 *t, const Obb *box, const V2 *v, f32 k) { loc(t, box, v); v2_scale(r, t, k); }
static inline f32 *box_edge(Box2 *b, s32 i) { return (f32 *)b + i; }
static inline f32 *v2_elem(V2 *v, s32 k) { return (f32 *)v + k; }
static inline s32 box_contains(const Box2 *b, const V2 *p) {
    s32 r = 0;
    if (b->min.x - 0.00001f <= p->x && p->x <= b->max.x + 0.00001f &&
        b->min.y - 0.00001f <= p->y && p->y <= b->max.y + 0.00001f)
        r = 1;
    return r;
}

static inline void v2_copy(V2 *d, const V2 *s) { *d = *s; }
static inline s32 s_get(const s32 *p, s32 i) { return p[i]; }
static inline s32 *s_at(s32 *p, s32 i) { p += i; return p; }

/* Slots que os temporários do C++ dividem. */
#define flags u90.f
#define hit uE0.h
#define depth uF0.d
#define p0 s60
#define p1 uE0.p
#define dv uF0.v
#define dd uF0.v
#define v_ s60
#define n_ s60

s32 FUN_00144b98(Obb *a, Obb *b, V2 *out) {
    Obb *s1 = a;
    Obb *s2 = b;
    V2 d;
    f32 sign;
    s32 pass;

    v2_sub(&d, &s1->pos, &s2->pos);
    if ((s1->r + s2->r) * (s1->r + s2->r) <= v2_dot(&d, &d) + 0.001f)
        return 0;
    sign = 1.0f;
    for (pass = 0; pass < 2; pass++) {
        f32 hx = s2->hx;
        f32 hy = s2->hy;
        f32 nx = -hx;
        f32 ny = -hy;
        Box2 box;
        {
            /* O inicializador vazio de uma union só avisa ao cc1 que o valor antigo morreu; não gera código. */
            union { Box2 b; } bt = {};
            v2_set(&bt.b.min, nx, ny);
            v2_set(&bt.b.max, hx, hy);
            box = bt.b;
        }
        {
        V2 e1, e2, rel, s60;
        V2 corner[4];
        union { V2 t; s32 f[4]; } u90;
        V2 t3, t4;
        s32 tbl[4][2];
        union { s32 h[4]; V2 p; } uE0;
        union { f32 d[4]; V2 v; } uF0;
        V2 s100, s110;
        Circ c1, c2;
        V2 w;
        s32 n;     /* reatribuída (3, depois 2): cada valor ganha o próprio registrador */
        s32 edge;  /* começa em 2 na tabela e volta como índice do laço das arestas */
        s32 *hitp;
        s32 cnt;
        V2 *cp;
        s32 *inside;
        cnt = 0;
        loc_scale(&e1, &e2, s2, &s1->axis[0], s1->hx);
        loc_scale(&e2, &rel, s2, &s1->axis[1], s1->hy);
        v2_sub(&rel, &s1->pos, &s2->pos);
        loc(&s60, s2, &rel);
        rel = s60;
        cp = corner;
        v2_sub(&s60, &rel, &e1); v2_add(&cp[0], &s60, &e2);
        v2_add(&u90.t, &rel, &e1); v2_add(&cp[1], &u90.t, &e2);
        v2_add(&t3, &rel, &e1); v2_sub(&cp[2], &t3, &e2);
        v2_sub(&t4, &rel, &e1); v2_sub(&cp[3], &t4, &e2);
        inside = flags;
        tbl[0][0] = 1;
        n = 3;
        tbl[0][1] = n;
        tbl[1][0] = 0;
        n = 2;
        tbl[1][1] = n;
        tbl[2][0] = 1;
        tbl[2][1] = 3;
        tbl[3][0] = 0;
        edge = 2;
        tbl[3][1] = edge;
        hitp = hit;
        lib_memset(inside, 0, 16);
        { s32 i;
        for (i = 0; i < 4; i++) {
            s32 in = box_contains(&box, &corner[i]);
            *s_at(inside, i) = in;
            cnt += in;
        } }
        if (cnt == 0) {
            if (pass != 0) {
                { s32 i;
                for (i = 0; i < 4; i++) {
                    v2_copy(&p0, &corner[i]);
                    v2_copy(&p1, &corner[((i + 1) & 3)]);
                    v2_sub(&dv, &p1, &p0);
                    {
                    for (edge = 0; edge < 4; edge++) {
                        if ((*v2_elem(&p0, edge & 1) < *box_edge(&box, edge) && *box_edge(&box, edge) < *v2_elem(&p1, edge & 1)) ||
                            (*box_edge(&box, edge) < *v2_elem(&p0, edge & 1) && *v2_elem(&p1, edge & 1) < *box_edge(&box, edge))) {
                            f32 inv = 1.0f / *v2_elem(&dv, edge & 1);
                            f32 tt = __builtin_fabsf((*box_edge(&box, edge) - *v2_elem(&p0, edge & 1)) * inv);
                            v2_scale(&s110, &dv, tt); v2_add(&s100, &p0, &s110);
                            if (box_contains(&box, &s100)) {
                                c1.p = a->pos;
                                c1.r = a->r;
                                c2.p = b->pos;
                                c2.r = b->r;
                                return FUN_00144a68(&c1, &c2, out);
                            }
                        }
                    } }
                } }
            }
        } else {
            s32 nh;
            if (out == 0)
                return 1;
            nh = 0;
            lib_memset(hitp, 0, 16);
            { s32 k;
            for (k = 0; k < 4; k++) {
                if (flags[k] != 0) {
                    { s32 m;
                    for (m = 0; m < 2; m++) {
                        if (flags[s_get(tbl[k], m)] == 0) {
                        f32 px, py;
                        s32 s_x, s_y;
                        v2_copy(&v_, &corner[s_get(tbl[k], m)]);
                        if (hx <= v_.x) px = hx;
                        else if (v_.x <= nx) px = nx;
                        else px = 0.0f;
                        if (hy <= v_.y) py = hy;
                        else if (v_.y <= ny) py = ny;
                        else py = 0.0f;
                        s_x = 0;
                        if (0.0f < px) s_x = 2;
                        s_y = 1;
                        if (0.0f < py) s_y = 3;
                        if (px == 0.0f) {
                            if (hit[s_y] == 0) nh++;
                            hit[s_y] = 1;
                        } else if (py == 0.0f) {
                            if (hit[s_x] == 0) nh++;
                            hit[s_x] = 1;
                        } else {
                            f32 tx, ty;
                            v2_sub(&dd, &v_, &corner[k]);
                            tx = (px - corner[k].x) * (1.0f / dd.x);
                            ty = (py - corner[k].y) * (1.0f / dd.y);
                            if (tx < ty && 0.0f <= tx) {
                                if (hit[s_x] == 0) nh++;
                                hit[s_x] = 1;
                            } else if (ty <= tx && 0.0f <= ty) {
                                if (hit[s_y] == 0) nh++;
                                hit[s_y] = 1;
                            }
                        }
                        }
                    } }
                }
            } }
            if (nh == 0) {
                { s32 k;
                for (k = 0; k < 4; k++) hit[k] = 1; }
            }
            lib_memset(depth, 0, 16);
            { s32 k;
            for (k = 0; k < 4; k++) {
                if (hit[k] != 0) {
                    { s32 m;
                    for (m = 0; m < 4; m++) {
                        if (flags[m] != 0) {
                            f32 f1 = 0.0f;
                            switch (k) {
                            case 0: f1 = corner[m].x - nx; break;
                            case 1: f1 = corner[m].y - ny; break;
                            case 2: f1 = hx - corner[m].x; break;
                            case 3: f1 = hy - corner[m].y; break;
                            }
                            depth[k] = depth[k] < f1 ? f1 : depth[k];
                        }
                    } }
                }
            } }
            {
                f32 best;
                n_.x = 0.0f;
                n_.y = 0.0f;
                best = n_.x;
                { s32 k;
                for (k = 0; k < 4; k++) {
                    if (hit[k] != 0) {
                        f32 dk = depth[k];
                        if (!(dk <= best)) {
                            n_.x = n_.y = 0.0f;
                            best = dk;
                            *v2_elem(&n_, k & 1) = depth[k];
                            if (k / 2 == 0) *v2_elem(&n_, k & 1) = -*v2_elem(&n_, k & 1);
                        }
                    }
                } }
                { wld(&w, s2, &n_); v2_scale(&s100, &w, sign); *out = s100; }
            }
            return 1;
        }
        }
        {
            Obb *tmp = s1;
            s1 = s2;
            s2 = tmp;
        }
        sign = -sign;
    }
    return 0;
}
