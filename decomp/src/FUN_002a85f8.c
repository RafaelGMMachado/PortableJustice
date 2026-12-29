/* FUN_002a85f8: passo de um pilar de particulas que sobe, fica no alto e desce: em cada fase solta fagulhas na borda
 * e por toda a altura. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Self {
    VE *vt;
    char p4[0x84];
    s32 phase;              /* 0x88 */
    s32 time;               /* 0x8C */
    f32 height;             /* 0x90 */
} Self;

extern V3 D_004D5838;
extern char D_006CAAC0[], D_006CAB18[], D_006CAB70[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_00196008(Self *);
extern void FUN_002a8560(Self *, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline V3 *getpos(Self *o)
{
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline void setpos(Self *o, V3 *p)
{
    VE *e = &o->vt[2];

    ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p);
}
static inline void ring(V3 *r, u16 ang)
{
    f32 c = FUN_00142c98(ang);
    f32 s = FUN_00142d50(ang);

    v3_set(r, c * 100.0f, s * 100.0f, 0.0f);
}
/* ponto na borda do circulo em volta do objeto; `zero` e' a altura do proprio circulo
 * (sem do/while: as notas de laco mudam a ordem das instrucoes no gcc 2.95) */
#define BORDA(at, dir) \
    ring(&dir, FUN_00188c60(self) % 0xFFFE); \
    zero = dir.z; \
    v3_add(&at, getpos(self), &dir)

static inline void subir(Self *self)
{
    V3 p, dir, at, at2;
    f32 zero;
    s32 i;

    self->height += 2.0f;
    p = *getpos(self);
    p.z += 2.0f;
    setpos(self, &p);
    for (i = 0; i < 50; i++) {
        BORDA(at, dir);
        at.z = getpos(self)->z + self->height;
        particle_add(D_006CAB18, &at, &D_004D5838, zero);
    }
    for (i = 0; i < 75; i++) {
        BORDA(at2, dir);
        at2.z = getpos(self)->z + FUN_00188c88(self) * self->height;
        particle_add(D_006CAB70, &at2, &D_004D5838, zero);
    }
    if (self->height >= 300.0f) {
        self->height = 300.0f;
        FUN_002a8560(self, 1);
    }
}
static inline void ficar(Self *self)
{
    V3 dir, at;
    V3 *q;
    f32 zero;
    s32 i;

    for (i = 0; i < 75; i++) {
        BORDA(at, dir);
        at.z = getpos(self)->z + FUN_00188c88(self) * 300.0f;
        q = &at;
        particle_add(D_006CAB70, q, &D_004D5838, zero);
    }
    if (self->time >= 180) {
        for (i = 0; i < 50; i++) {
            BORDA(at, dir);
            at.z = getpos(self)->z + self->height;
            particle_add(D_006CAAC0, q, &D_004D5838, zero);
        }
        self->height += 1.5f;
        if (self->height >= 300.0f) {
            self->height = zero;
            self->time = 0;
        }
    }
}
static inline void descer(Self *self)
{
    V3 p, dir, at;
    V3 *q;
    f32 zero;
    s32 i;

    if (self->time == 1)
        self->height = 300.0f;
    self->height -= 2.0f;
    p = *getpos(self);
    p.z -= 2.0f;
    setpos(self, &p);
    for (i = 0; i < 75; i++) {
        BORDA(at, dir);
        at.z = getpos(self)->z + FUN_00188c88(self) * self->height;
        q = &at;
        particle_add(D_006CAB70, q, &D_004D5838, zero);
    }
    for (i = 0; i < 50; i++) {
        BORDA(at, dir);
        at.z = getpos(self)->z + self->height;
        particle_add(D_006CAB18, q, &D_004D5838, zero);
    }
    if (self->height <= zero) {
        self->height = zero;
        FUN_002a8560(self, 3);
    }
}

void CylindricalForceField_v23(Self *self)
{
    FUN_00196008(self);
    self->time++;
    if (self->phase == 0)
        subir(self);
    else if (self->phase == 1)
        ficar(self);
    else if (self->phase == 2)
        descer(self);
}
