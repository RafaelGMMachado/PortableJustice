/* FUN_00314480: ataque em tres ondas de choque: nos quadros 0x2C, 0x78 e 0xD9 toca o som e treme a camera; cada
 * onda abre um circulo de particulas que fere cada jogador alcancado (as duas primeiras so perto da mesma altura).
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Self {
    VE *vt;
    char p4[0x4A0];
    s32 done;               /* 0x4A4 */
    char p4A8[0x10];
    s32 frame;              /* 0x4B8 */
    char p4BC[0x14];
    f32 r1, r2, r3;         /* 0x4D0: raio de cada onda */
} Self;
struct Tab { char p0[0x6C]; Obj *obj; char p70[0x48]; };   /* 0xB8 por jogador */

#ifdef __mips__
asm(".extern D_003FBEB0, 4");
#endif
extern struct { s32 v; } D_003FBEB0;
extern volatile struct { s32 v; } D_003FBEB4;    /* jogador 0 / 1 ja atingido */
extern f32 D_003FBEE8, D_003FBEEC, D_003FBEF0;
extern struct Tab D_006C2D60[];
extern char D_003EB200[], D_003EB538[], D_003EB550[], D_003EB568[], D_003EB580[];
extern char D_006CE690[], D_006CE6E8[], D_006CE740[], D_006CE798[];

extern f32 sqrtf(f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_0015ead0(s32, f32);
extern void FUN_00314c28(Self *, char *, f32 *, char *, s32, f32, f32, f32);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, void *, void *, void *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, void *, void *, void *);
#endif
extern void FUN_002cae10(Self *, char *);
extern void FUN_00313a08(Self *);

static inline V3 *getpos(void *o)
{
    VE *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline f32 dist2d(void *a, void *b)
{
    V3 *p = getpos(a);
    V3 *q = getpos(b);
    f32 dx = p->x - q->x;
    f32 dy = p->y - q->y;

    return sqrtf(dx * dx + dy * dy);
}
static inline f32 acima(void *a, void *b)
{
    V3 *p = getpos(a);
    V3 *q = getpos(b);

    return p->z - q->z;
}
#ifdef __mips__
#define fere(alvo, self) FUN_00163408(alvo, self, 500.0f, 500.0f, 0x10000000, 0, 0, 0, 0)
#else
#define fere(alvo, self) FUN_00163408(500.0f, 500.0f, alvo, self, 0x10000000, 0, 0, 0, 0)
#endif

void FUN_00314480(Self *self)
{
    V3 pos;
    f32 d0, d1;
    void *snd;
    struct Tab *tab;

    if (self->frame == 1) {
        D_003FBEB4.v = 0;
        D_003FBEB0.v = 0;
    }
    D_003FBEB0.v = 0;
    D_003FBEB4.v = 0;
    tab = D_006C2D60;
    if (self->frame == 0x2C) {
        snd = lump_get_entry(D_003EB200, D_003EB538, 1);
        pos = *getpos(self);
        FUN_001a4640(snd, &pos, 1.0f);
        FUN_0015ead0(0, 5.0f);
    }
    if (self->frame == 0x78) {
        snd = lump_get_entry(D_003EB200, D_003EB550, 1);
        pos = *getpos(self);
        FUN_001a4640(snd, &pos, 1.0f);
        FUN_0015ead0(0, 10.0f);
    }
    if (self->frame == 0xD9) {
        snd = lump_get_entry(D_003EB200, D_003EB568, 1);
        pos = *getpos(self);
        FUN_001a4640(snd, &pos, 1.0f);
        FUN_0015ead0(0, 15.0f);
    }
    d0 = dist2d(tab[0].obj, self);
    d1 = dist2d(tab[1].obj, self);
    if (self->frame >= 0x2C) {
        FUN_00314c28(self, D_006CE690, &self->r1, 0, 0, D_003FBEE8, 5.0f, 0.0f);
        if (self->r1 <= D_003FBEE8) {
            if (d0 <= self->r1 && !D_003FBEB0.v && acima(D_006C2D60[0].obj, self) <= 24.0f) {
                fere(D_006C2D60[0].obj, self);
                D_003FBEB0.v = 1;
            }
            if (d1 <= self->r1 && !D_003FBEB4.v && acima(D_006C2D60[1].obj, self) <= 24.0f) {
                fere(D_006C2D60[1].obj, self);
                D_003FBEB4.v = 1;
            }
        }
    }
    if (self->frame >= 0x78) {
        FUN_00314c28(self, D_006CE6E8, &self->r2, 0, 0, D_003FBEEC, 5.0f, 0.0f);
        if (self->r2 <= D_003FBEEC) {
            if (d0 <= self->r2 && !D_003FBEB0.v && acima(D_006C2D60[0].obj, self) <= 24.0f) {
                fere(D_006C2D60[0].obj, self);
                D_003FBEB0.v = 1;
            }
            if (d1 <= self->r2 && !D_003FBEB4.v && acima(D_006C2D60[1].obj, self) <= 24.0f) {
                fere(D_006C2D60[1].obj, self);
                D_003FBEB4.v = 1;
            }
        }
    }
    if (self->frame >= 0xD9) {
        FUN_00314c28(self, D_006CE740, &self->r3, D_006CE798, 1, D_003FBEF0, 5.0f, 144.0f);
        if (self->r3 <= D_003FBEF0) {
            if (d0 <= self->r3 && !D_003FBEB0.v) {
                fere(D_006C2D60[0].obj, self);
                D_003FBEB0.v = 1;
            }
            if (d1 <= self->r3 && !D_003FBEB4.v) {
                fere(D_006C2D60[1].obj, self);
                D_003FBEB4.v = 1;
            }
        }
    }
    if (self->frame == 0xDC) {
        self->done = 1;
        FUN_002cae10(self, D_003EB580);
    }
    if (self->done && self->frame - 0xDC >= 300) {
        self->done = 0;
        self->r1 = self->r2 = self->r3 = 0.0f;
        FUN_00313a08(self);
    }
}
