/* FUN_002089a8 (SpellBatSwarm): solta um anel de partículas em volta de um ponto; no primeiro raio (10), também o clarão
 * e o som. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

extern char D_006C4F98[], D_006C4FF0[], D_003DBB10[];
extern V3 D_004D5838;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern char *FUN_001c0498(s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

void FUN_002089a8(void *self, V3 *pos, f32 radius)
{
    V3 p = *pos;
    V3 d;
    V3 t;
    s32 ang;
    s32 i;

    for (ang = 0; ang < 0xFFFE; ang += 1000) {
        f32 s = FUN_00142c98(ang);
        f32 c = FUN_00142d50(ang);

        v3_set(&d, s, c, 0.0f);
        v3_scale(&d, radius);
        v3_add3(&t, &p, &d);
        particle_add(D_006C4F98, &t, &d, 0.0f);
    }
    if (radius == 10.0f) {
        void *snd;

        for (i = 2; i >= 0; i--)
            particle_add(D_006C4FF0, &p, &D_004D5838, 0.0f);
        snd = lump_get_entry(FUN_001c0498(2), D_003DBB10, 1);
        d = *pos;
        FUN_001a4640(snd, &d, 3.0f);
    }
}
