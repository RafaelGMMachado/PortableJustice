/* FUN_00143640: inverte a matriz 4x4 de origem por Gauss-Jordan com pivo por coluna; devolve a
 * identidade se a matriz for singular. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Mat44 { f32 m[4][4]; } Mat44;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00140ff0(Mat44 *);

static inline void mat_clear(Mat44 *m)
{
    lib_memset(m, 0, sizeof(Mat44));
}

static inline f32 absf(f32 v)
{
    return __builtin_fabsf(v);
}

void FUN_00143640(Mat44 *self, Mat44 *src)
{
    Mat44 tmp;
    s32 i, j, k;

    mat_clear(&tmp);
    tmp = *src;
    FUN_00140ff0(self);
    for (i = 0; i != 4; i++) {
        f32 pivot = tmp.m[i][i];
        s32 best = i;
        f32 inv;

        for (j = i + 1; j != 4; j++) {
            if (absf(pivot) < absf(tmp.m[i][j])) {
                pivot = tmp.m[i][j];
                best = j;
            }
        }
        if (best != i) {
            for (j = 0; j != 4; j++) {
                f32 t;

                t = self->m[j][i];
                self->m[j][i] = self->m[j][best];
                self->m[j][best] = t;
                t = tmp.m[j][i];
                tmp.m[j][i] = tmp.m[j][best];
                tmp.m[j][best] = t;
            }
        }
        if (absf(pivot) <= 0.0001f) {
            FUN_00140ff0(self);
            return;
        }
        inv = 1.0f / pivot;
        for (j = 0; j != 4; j++) {
            tmp.m[j][i] *= inv;
            self->m[j][i] *= inv;
        }
        for (j = 0; j != 4; j++) {
            if (j != i) {
                pivot = tmp.m[i][j];

                for (k = 0; k != 4; k++) {
                    tmp.m[k][j] -= tmp.m[k][i] * pivot;
                    self->m[k][j] -= self->m[k][i] * pivot;
                }
            }
        }
    }
}
