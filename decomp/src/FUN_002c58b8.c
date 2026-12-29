/* FUN_002c58b8: ao chegar perto do ponto de retorno (menos de 64), para, volta a posicao e a
 * direcao e troca a animacao; no quadro 0x78 toca a animacao de espera. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef V2 *(*GetPos)(void *);
typedef void (*SetPos)(void *, V2 *);
typedef void (*SetDir)(void *, s32);

typedef struct Self {
    VEnt *vt;
    char pad4[0x488];
    V2 home;
    char pad494[0x24];
    s32 frame;
    char pad4BC[0x10C];
    s32 moving;            /* 0x5C8 */
    s32 active;            /* 0x5CC */
} Self;

extern char D_003E6BF8[];
extern char D_003E6C98[];

extern f32 sqrtf(f32);
extern void FUN_002caaf0(Self *, s32);
extern void FUN_002cae10(Self *, char *);

static inline V2 *get_pos(Self *s) {
    VEnt *e = &s->vt[1];

    return ((GetPos)e->fn)((char *)s + e->delta);
}

static inline void set_pos(Self *s, V2 *p) {
    VEnt *e = &s->vt[2];

    ((SetPos)e->fn)((char *)s + e->delta, p);
}

static inline void set_dir(Self *s, s32 a) {
    VEnt *e = &s->vt[4];

    ((SetDir)e->fn)((char *)s + e->delta, a);
}

static inline f32 dist(V2 *a, V2 *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

void FUN_002c58b8(Self *self) {
    if (self->active != 0) {
        V2 *home = &self->home;
        f32 d = dist(get_pos(self), home);

        if (d < 64.0f) {
            if (self->moving != 0) {
                FUN_002caaf0(self, -1);
                self->moving = 0;
                if (7.5f < d)
                    set_pos(self, home);
                set_dir(self, -0x4000);
                FUN_002cae10(self, D_003E6BF8);
            }
        }
        if (self->frame == 0x78 && self->moving == 0) {
            FUN_002cae10(self, D_003E6C98);
            self->active = 0;
            set_pos(self, home);
        }
    }
}
