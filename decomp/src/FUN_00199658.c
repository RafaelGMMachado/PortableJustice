/* FUN_00199658: monta as particulas a partir da envoltoria convexa dos pontos de `src`, repetida em `layers`
 * camadas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Particle { V3 pos, vel; } Particle;
typedef struct Rope {
    s32 count;              /* 0x00 */
    char p04[0x10];
    Particle *p;            /* 0x14 */
    char p18[0x5C];
    s32 layers;             /* 0x74 */
    s32 nsrc;               /* 0x78 */
    V3 *src;                /* 0x7C */
} Rope;

extern void *lib_memcpy(void *, const void *, u32);
extern void FUN_0038a520(V3 *, V3 *, V3 *, s32, s32);
extern void FUN_0038aa28(V3 *, V3 *, s32);
extern void FUN_00196f30(Rope *, s32);

static inline void v2_set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline f32 v2_dot(const V2 *a, const V2 *b) { return a->x * b->x + a->y * b->y; }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
/* construtor de um vetor de n + 1 elementos */
static inline void v3_array(V3 *p, s32 n)
{
    do {
        p->x = 0.0f;
        p->y = 0.0f;
        p->z = 0.0f;
        n--;
        p++;
    } while (n != -1);
}

/* std::sort da SGI: introsort e depois a insercao final */
static inline s32 lg(s32 n)
{
    s32 k;

    for (k = 0; n != 1; n >>= 1)
        k++;
    return k;
}
static inline void sort(V3 *first, V3 *last)
{
    if (first != last) {
        FUN_0038a520(first, last, 0, lg(last - first) * 2, 0);
        FUN_0038aa28(first, last, 0);
    }
}

void FUN_00199658(Rope *self)
{
    if (self->src) {
        V3 pts[160];
        V3 hull[320];
        V3 p, edge, to;
        V2 n1, d1, n2, d2;
        s32 k, i, m, j, l;
        f32 z;

        v3_array(pts, 159);
        lib_memcpy(pts, self->src, self->nsrc * sizeof(V3));
        sort(pts, pts + self->nsrc);
        k = 0;
        v3_array(hull, 319);
        *&hull[k++] = pts[0];
        *&hull[k++] = pts[1];
        for (i = 2; i < self->nsrc; i++) {
            p = pts[i];
            while (k >= 2) {
                v3_sub(&edge, &hull[k - 1], &hull[k - 2]);
                v3_sub(&to, &p, &hull[k - 1]);
                v2_set(&n1, edge.y, -edge.x);
                v2_set(&d1, to.x, to.y);
                if (!(v2_dot(&n1, &d1) < 0.001f))
                    break;
                k--;
            }
            *&hull[k++] = p;
        }
        *&hull[k++] = (pts + self->nsrc)[-1];
        *&hull[k++] = (pts + self->nsrc)[-2];
        for (m = self->nsrc - 3; m >= 0; m--) {
            p = pts[m];
            while (k >= 2) {
                v3_sub(&edge, &hull[k - 1], &hull[k - 2]);
                v3_sub(&to, &p, &hull[k - 1]);
                v2_set(&n2, edge.y, -edge.x);
                v2_set(&d2, to.x, to.y);
                if (!(v2_dot(&n2, &d2) < 0.001f))
                    break;
                k--;
            }
            *&hull[k++] = p;
        }
        FUN_00196f30(self, self->layers * k);
        z = 0.0f;
        for (j = 0; j < self->layers; j++) {
            for (l = 0; l < k; l++) {
                self->p[j * k + l].pos = *&hull[l];
                self->p[j * k + l].pos.z += z;
                z += 0.065f;
            }
        }
    }
}
