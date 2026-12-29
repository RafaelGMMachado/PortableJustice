/* Junta os caminhos de mesmo nome cujas pontas estão próximas. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7850, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Point {
    V3 pos;
    char pad0C[0x34];
} Point;            /* 0x40 */

typedef struct Path {
    char *name;     /* 0x00 */
    s32 count;      /* 0x04 */
    s32 f8;         /* 0x08 */
    s32 fC;
    s32 f10;
    Point *points;  /* 0x14 */
} Path;

extern s32 D_003F7850;
extern Path *D_00575530[];

extern f32 sqrtf(f32);
extern s32 lib_strcmp(char *, char *);
extern void *FUN_0017b380(s32);
extern Path *FUN_00167508(Path *self, Path *a, Path *b, s32 skip);
extern void FUN_00166760(Path *);
extern void FUN_00166738(Path *);

static inline f32 dist(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

void FUN_001668a0(void)
{
    s32 i, j, k;

again:
    for (i = 0; i < D_003F7850; i++) {
        Path *a = D_00575530[i];
        s32 best = -1;
        Path *b;
        f32 min = 1.0e8f;

        for (j = 0; j < D_003F7850; j++) {
            if (j != i) {
                b = D_00575530[j];

                if (a->f8 == b->f8 && lib_strcmp(a->name, b->name) == 0) {
                    f32 d = dist(&a->points[a->count - 1].pos, &b->points[0].pos);

                    if (d < 96.0f && d < min) {
                        min = d;
                        best = j;
                    }
                }
            }
        }
        if (best != -1) {
            Path *n;

            b = D_00575530[best];
            if (dist(&a->points[0].pos, &b->points[b->count - 1].pos) < 96.0f)
                n = FUN_00167508(FUN_0017b380(sizeof(Path)), a, b, 1);
            else
                n = FUN_00167508(FUN_0017b380(sizeof(Path)), a, b, 0);
            FUN_00166760(a);
            FUN_00166760(b);
            FUN_00166738(n);
            goto again;
        }
    }
    for (k = 0; k < D_003F7850; k++)
        ;
}
