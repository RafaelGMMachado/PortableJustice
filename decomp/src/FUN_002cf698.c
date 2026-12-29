#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define POS(o) VC(V3 *, o, 0x8)

typedef struct Onda {
    V3 pos;             /* 0x00 */
    V3 frente;          /* 0x0C */
    V3 lado;            /* 0x18 */
    V3 t;               /* 0x24 */
    s32 f30;
    s32 f34;
    s32 f38;
    V3 v3C;             /* 0x3C */
    s32 f48;
    s32 f4C;
    char p50[0x14];
} Onda;

typedef struct Boss {
    char *vt;
    s16 ang;            /* 0x04 */
    char p6[0x502];
    s32 f508;           /* 0x508 */
    s32 f50C, f510;
    s32 f514;           /* 0x514 */
    char p518[0x14];
    s32 f52C;           /* 0x52C */
    s32 f530;           /* 0x530 */
    char p534[0xB8];
    Onda onda[2];       /* 0x5EC */
} Boss;

asm(".extern D_003F9AD8, 4");
asm(".extern D_003F9AC8, 4");
extern char *D_003F9AD8;
extern char *D_003F9AC8;
extern char D_003E72E8[];

extern void FUN_002cae10(void *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_002cfbf0(Onda *);
extern void FUN_002cf648(Boss *, s32);
extern s32 FUN_002cb490(Boss *);
extern void FUN_002cdc00(void *, s32);
extern void FUN_002d0d88(void *, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }

static inline void onda_zera(Onda *o)
{
    v3_set(&o->t, 0.0f, 0.0f, 0.0f);
    o->f30 = 0x5A;
    o->f34 = 0x1E;
    o->f4C = 0;
    v3_set(&o->v3C, 0.0f, 0.0f, 0.0f);
    o->f48 = 0;
}

void FUN_002cf698(Boss *self)
{
    s32 i;

    if (self->f514 == 1) {
        s32 j;

        FUN_002cae10(self, D_003E72E8);
        self->f530++;
        for (j = 0; j < 2; j++) {
            self->onda[j].t.x = 0.0f;
            self->onda[j].t.y = 0.0f;
            self->onda[j].t.z = 0.0f;
            self->onda[j].f30 = 0x5A;
            self->onda[j].f34 = 0x1E;
            self->onda[j].f4C = 0;
            self->onda[j].v3C.x = 0.0f;
            self->onda[j].v3C.y = 0.0f;
            self->onda[j].v3C.z = 0.0f;
            self->onda[j].f48 = 0;
        }
    } else {
        s32 inicio = 0x37;      /* fora do teste: carregada antes da comparacao de float */

        if (self->f514 >= 0x37 && self->onda[1].t.x < 1.0f) {
            if (self->f514 == inicio) {
                V3 a;
                V3 b;
                V3 pos;
                V3 t;
                V3 u;
                V3 w;

                v3_set(&a, 0.0f, 0.0f, 0.0f);
                v3_set(&b, 0.0f, 0.0f, 0.0f);
                FUN_0017e2c0(VC(void *, VC(void *, self, 0x138), 0x10), ({ pos = *POS(self); &pos; }), VC(s32, self, 0x18),
                             VC(void *, VC(void *, VC(void *, self, 0x120), 0x40), 0x58), 1, &b, 0,
                             VC(f32, self, 0x78));
                FUN_0017e2c0(VC(void *, VC(void *, self, 0x138), 0x10), ({ pos = *POS(self); &pos; }), VC(s32, self, 0x18),
                             VC(void *, VC(void *, VC(void *, self, 0x120), 0x40), 0x58), 0, &a, 0,
                             VC(f32, self, 0x78));
                pos = *POS(self);
                pos.z += 20.0f;
                self->onda[0].pos = pos;
                v3_set(&t, FUN_00142c98(self->ang), FUN_00142d50(self->ang), 0.0f);
                self->onda[0].frente = t;
                v3_set(&t, FUN_00142d50(self->ang), -FUN_00142c98(self->ang), 0.0f);
                self->onda[0].lado = t;
                self->onda[1].pos = pos;
                v3_set(&u, FUN_00142c98(self->ang), FUN_00142d50(self->ang), 0.0f);
                v3_neg(&t, &u);
                self->onda[1].frente = t;
                v3_set(&w, FUN_00142d50(self->ang), -FUN_00142c98(self->ang), 0.0f);
                v3_neg(&t, &w);
                self->onda[1].lado = t;
                FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9AC8, 1), self, 1.0f);
            }
            for (i = 0; i < 2; i++)
                FUN_002cfbf0(&self->onda[i]);
        }
    }
    if (self->onda[1].t.x >= 1.0f) {
        if (self->f530 < self->f52C) {
            FUN_002cf648(self, 5);
            return;
        }
        if (FUN_002cb490(self)) {
            if (self->f508 == 1)
                FUN_002cdc00(self, 0);
            else
                FUN_002d0d88(self, 1);
            self->f530 = 0;
        }
    }
}
