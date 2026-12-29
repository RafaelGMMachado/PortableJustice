/* Atualizacao de um item que quica: integra a velocidade, bate no chao, procura quem o pegue e
 * some no fim da vida. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct {
    struct VEnt *vt;
    u8 pad4[0x54];
    s32 sound;
    u8 pad5C[0x90 - 0x5C];
    s32 moving;
    s32 kind;
    u8 pad98[4];
    f32 floor;
    s32 held;
    u8 padA4[8];
    V3 vel;
    u8 padB8[4];
    s32 glow;
    s32 alpha;
    s32 age;
    s32 life;
} Self;
typedef struct { u8 pad0[0x6C]; Obj *obj; u8 pad70[0xB8 - 0x70]; } Player;

extern s32 D_003F7368;
extern s32 D_003FABCC;
extern s32 D_003FABE0[2];
extern Player D_006C2D60[];

extern s32 FUN_00181f50(void *, s32);
extern void FUN_00279cf0(Self *);
extern s32 FUN_00279da0(Self *);
extern void FUN_00279b78(Self *, Obj *);
extern void FUN_00182110(Self *);
extern f32 FUN_001b5610(s32 world, V3 *pos, f32 r);
extern f32 sqrtf(f32);
extern f32 fabsf(f32);

typedef V3 *(*PosFn)(void *);
typedef void (*SetPosFn)(void *, V3 *);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))

static inline f32 dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

static inline void v3add_scaled(V3 *p, V3 *v, f32 s)
{
    f32 x = v->x * s;
    f32 y = v->y * s;
    f32 z = v->z * s;

    p->x += x;
    p->y += y;
    p->z += z;
}

void ExperienceProp_v23(Self *self)
{
    V3 p;
    s32 i;

    self->sound = FUN_00181f50(self, 600);
    if (self->sound != 0) {
        FUN_00279cf0(self);
        if (self->held == 0)
            FUN_00279da0(self);
        p = *VCALL(PosFn, self, 1);
        if (self->moving != 0) {
            f32 h;

            p.x += self->vel.x * 0.016666668f;
            p.y += self->vel.y * 0.016666668f;
            p.z += self->vel.z * 0.016666668f;
            h = FUN_001b5610(D_003F7368, &p, 6.0f);
            if (self->floor < h)
                self->floor = h;
            if (p.z < self->floor) {
                p.z = self->floor;
                self->vel.z *= -0.6f;
                self->held = 0;
                /* volatile: o original grava vel.z antes do abs.s em vez de po-lo no delay slot. */
                if (fabsf(*(volatile f32 *)&self->vel.z) < 10.0f) {
                    p.z = self->floor;
                    self->vel.z = 0.0f;
                    self->moving = 0;
                }
            }
        }
        ((SetPosFn)self->vt[2].fn)((char *)self + self->vt[2].delta, &p);
        if (self->held == 0) {
            for (i = 0; i < D_003FABCC; i++) {
                Obj *o = D_006C2D60[D_003FABE0[i]].obj;
                V3 *a = VCALL(PosFn, o, 1);
                V3 *b = VCALL(PosFn, self, 1);

                if (dist(a, b) < 6.0f) {
                    FUN_00279b78(self, o);
                    FUN_00182110(self);
                    return;
                }
            }
        }
    }
    {
    s32 fade = 120;
    s32 start = self->life - fade;
    if (self->age > start) {
        f32 t = (f32)(self->age - start) / (f32)fade;

        if (t > 1.0f)
            t = 1.0f;
        /* Os dois ramos iguais deixam no asm a leitura morta de kind. */
        if (self->kind)
            self->alpha = self->glow = (s32)(t * -255.0f + 255.0f);
        else
            self->alpha = self->glow = (s32)(t * -255.0f + 255.0f);
    }
    }
    if (++self->age > self->life)
        FUN_00182110(self);
}
