#include "../include/common.h"

typedef struct {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 tx;
    f32 ty;
} Mat329670;

void FUN_00329670(Mat329670 *m) {
    m->d = m->a = 1.0f;
    m->b = m->c = 0.0f;
    m->tx = m->ty = 0.0f;
}
