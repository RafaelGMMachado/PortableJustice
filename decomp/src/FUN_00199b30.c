/* FUN_00199b30: desenha a corda (pares de pontos ligados por linha) e, com glow, halos espacados ao longo dela.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { V3 pos; V3 prev; } Point;
typedef struct { s32 n; char pad4[0x10]; Point *pts; } Rope;

extern s32 D_003FAC0C;
extern void FUN_0018c398(V3 *, V3 *, f32, u8, u8, u8, u8, u8, u8, u8, u8);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern f32 sqrtf(f32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline f32 v3_len(V3 *a) { return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z); }

void FUN_00199b30(Rope *self, u32 color, s32 glow, f32 alpha)
{
    V3 last;
    V3 a, b;
    V3 pt, d, c;
    s32 i;

    if (alpha < 0.0f) alpha = 0.018f;
    v3_set(&last, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < self->n - 1; i++) {
        u32 r = color & 0xFF, g = color >> 8, bl = color >> 16;
        a = self->pts[i].pos;
        b = self->pts[i + 1].pos;
        FUN_0018c398(&a, &b, 1.0f, r, g, bl, color >> 24, r, g, bl, color >> 24);
        if (glow) {
            f32 len, t;
            v3_sub(&a, &self->pts[i + 1].pos, &self->pts[i].pos);
            len = v3_len(&a);
            for (t = 0.0f; t < len; t += 5.5f) {
                c = a;
                v3_scale(&d, &c, t / len);
                v3_add(&pt, &self->pts[i].pos, &d);
                v3_sub(&d, &pt, &last);
                if (v3_len(&d) > 3.0f) {
                    face_sprite_add(&pt, 10.0f, 5000.0f, r, g & 0xFF, bl & 0xFF, (s32)(alpha * 255.0f), D_003FAC0C, 0, 2);
                    last = pt;
                }
            }
        }
    }
}
