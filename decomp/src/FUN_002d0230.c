/* FUN_002d0230: estados de um ataque com quatro particulas orbitando (hipotese). */
#include "../include/function_names.h"
asm(".extern D_003F9AD0, 4");
asm(".extern D_003F9AD8, 4");
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct Elem {
    V3 pos;             /* 0x00 */
    char padC[0x18];
    V3 vel;             /* 0x24 */
    s32 life;           /* 0x30 */
    s32 ang;            /* 0x34 */
    s32 f38;
    s32 f3C;
    s32 f40;
    char pad44[8];
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    char pad60[4];
} Elem;

typedef struct Self {
    VE *vt;             /* 0x000 */
    char pad4[0x504];
    s32 mode;           /* 0x508 */
    char pad50C[8];
    s32 state;          /* 0x514 */
    char pad518[0x28];
    s32 f540;           /* 0x540 */
    char pad544[0x170];
    Elem e[4];          /* 0x6B4 */
    s32 sound;          /* 0x844 */
} Self;

typedef V3 *(*PosFn)(void *);

extern char D_003E72E8[];
extern char *D_003F9AD0;
extern char *D_003F9AD8;

extern void FUN_002cae10(Self *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Self *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern void FUN_002d0468(Elem *);
extern void FUN_002d1d18(Self *, s32, s32);
extern s32 FUN_002cb490(Self *);
extern void FUN_002cdc00(Self *, s32);
extern void FUN_002d0d88(Self *, s32);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline s32 gt(s32 a, s32 b) { return a > b; }

static inline void v3_cp(V3 *d, V3 *s) { *d = *s; }
static inline Elem *el(Self *s, s32 i) { return &s->e[i]; }
static inline void setang(Elem *e, s32 a) { e->ang = a; }
static inline void setpos(Elem *e, V3 *p) { e->pos = *p; }
void FUN_002d0230(Self *self)
{
    s32 i;

    if (self->state == 1) {
        s32 ang;

        FUN_002cae10(self, D_003E72E8);
        for (i = 0, ang = 0; i < 4; i++) {
            self->e[i].vel.x = 0.0f;
            self->e[i].vel.y = 0.0f;
            self->e[i].vel.z = 0.0f;
            self->e[i].life = 600;
            { setpos(&self->e[i], ((PosFn)self->vt[1].fn)((char *)self + self->vt[1].delta));
            self->e[i].ang = ang;
            self->e[i].f38 = 0;
            self->e[i].f4C = 0;
            self->e[i].f50 = 0;
            self->e[i].f54 = 0;
            self->e[i].f58 = 0;
            self->e[i].f5C = 0;
            self->e[i].f3C = 0;
            self->e[i].f40 = 0;
            }
            ang += 0x3FFF;
        }
    } else if (self->state == 100) {
        self->sound = FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9AD0, 1), self, 1.0f);
        FUN_001a36b8(self->sound);
    } else if (self->state >= 100) {
        if (self->e[3].vel.x < 1.0f) {
            {
                s32 j;

                for (j = 0; j < 4; j++)
                    FUN_002d0468(&self->e[j]);
            }
            if (gt(self->state, 200)) {
                self->f540++;
                FUN_002d1d18(self, self->f540, 0);
                if (self->state == 450)
                    self->f540 = 0;
            }
        }
    }
    if (self->e[3].vel.x >= 1.0f) {
        if (self->sound >= 0) {
            FUN_001a4038(self->sound);
            self->sound = -1;
        }
        if (FUN_002cb490(self)) {
            if (self->mode == 1)
                FUN_002cdc00(self, 0);
            else
                FUN_002d0d88(self, 1);
        }
    }
}
