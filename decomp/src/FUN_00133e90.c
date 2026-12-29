/* FUN_00133e90: rastro de quatro feixes atrás ou à frente do dono: conforme o quadro do efeito, joga os pontos 700
 * unidades na direção do olhar, recria os feixes no quadro 8 e solta o clarão no 1 e no 15. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Handle { void *ref; s32 p4; } Handle;
struct Self {
    void *p0;
    Handle owner;           /* 0x04 */
    u32 flags;    /* 0x0C */
    s32 beam[4];            /* 0x10 */
    V3 p[6];                /* 0x20 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define YAW(o) vint(o, 0x18)

extern char D_004D53C0[];

extern void FUN_001346e8(void *, void *, V3 *, V3 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018e058(s32, V3 *, V3 *, f32);
extern void FUN_0018e298(s32);
extern void *handle_target(Handle *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_00133e90(struct Self *self)
{
    struct { V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; } l;
    s32 i;

    if ((self->flags & 0x1E) != 2) {
        f32 s = FUN_00142c98(YAW(handle_target(&self->owner)));
        f32 k;

        v3set(&l.a, s, FUN_00142d50(YAW(handle_target(&self->owner))), 0.0f);
        k = -700.0f;
        if ((self->flags >> 1 & 0xF) >= 9)
            k = 700.0f;
        v3scale(&l.a, &l.a, k);
        if ((self->flags & 0x1E) == 30) {
            void *fx = D_004D53C0;
            void *o = handle_target(&self->owner);
            V3 *p = POS(handle_target(&self->owner));

            v3add(&l.b, POS(handle_target(&self->owner)), &l.a);
            FUN_001346e8(fx, o, p, &l.b);
        }
        if ((self->flags & 0x1E) == 16) {
            FUN_0018e298(self->beam[0]);
            FUN_0018e298(self->beam[2]);
            FUN_0018e298(self->beam[1]);
            FUN_0018e298(self->beam[3]);
            self->beam[0] = FUN_0018de00(3, 2500, 0.2f, 2, 64, 15, 15, 255);
            self->beam[1] = FUN_0018de00(3, 2500, 0.2f, 2, 64, 15, 15, 255);
            self->beam[2] = FUN_0018de00(3, 1500, 0.2f, 2, 102, 102, 0, 255);
            self->beam[3] = FUN_0018de00(3, 1500, 0.2f, 2, 102, 102, 0, 255);
            for (i = 9; i >= 0; i--) {
                v3add(&l.b, &self->p[0], &l.a);
                v3add(&l.c, &self->p[1], &l.a);
                FUN_0018e058(self->beam[0], &l.b, &l.c, 1.0f);
                v3add(&l.b, &self->p[1], &l.a);
                v3add(&l.d, &self->p[4], &l.a);
                FUN_0018e058(self->beam[2], &l.b, &l.d, 1.0f);
                v3add(&l.b, &self->p[2], &l.a);
                v3add(&l.c, &self->p[3], &l.a);
                FUN_0018e058(self->beam[1], &l.b, &l.c, 1.0f);
                v3add(&l.b, &self->p[3], &l.a);
                v3add(&l.c, &self->p[5], &l.a);
                FUN_0018e058(self->beam[3], &l.b, &l.c, 1.0f);
            }
        }
        v3add(&l.b, &self->p[0], &l.a);
        v3add(&l.c, &self->p[1], &l.a);
        FUN_0018e058(self->beam[0], &l.b, &l.c, 1.0f);
        v3add(&l.b, &self->p[1], &l.a);
        v3add(&l.c, &self->p[4], &l.a);
        FUN_0018e058(self->beam[2], &l.b, &l.c, 1.0f);
        v3add(&l.b, &self->p[2], &l.a);
        v3add(&l.c, &self->p[3], &l.a);
        FUN_0018e058(self->beam[1], &l.b, &l.c, 1.0f);
        v3add(&l.b, &self->p[3], &l.a);
        v3add(&l.c, &self->p[5], &l.a);
        FUN_0018e058(self->beam[3], &l.b, &l.c, 1.0f);
    } else {
        f32 s = FUN_00142c98(YAW(handle_target(&self->owner)));

        v3set(&l.a, s, FUN_00142d50(YAW(handle_target(&self->owner))), 0.0f);
        v3scale(&l.a, &l.a, -700.0f);
        {
            void *fx = D_004D53C0;
            void *o = handle_target(&self->owner);

            v3add(&l.b, POS(handle_target(&self->owner)), &l.a);
            FUN_001346e8(fx, o, &l.b, POS(handle_target(&self->owner)));
        }
        l.b = self->p[0];
        l.c = self->p[1];
        FUN_0018e058(self->beam[0], &l.b, &l.c, 1.0f);
        l.b = self->p[1];
        l.c = self->p[4];
        FUN_0018e058(self->beam[2], &l.b, &l.c, 1.0f);
        l.b = self->p[2];
        l.c = self->p[3];
        FUN_0018e058(self->beam[1], &l.b, &l.c, 1.0f);
        l.b = self->p[3];
        l.c = self->p[5];
        FUN_0018e058(self->beam[3], &l.b, &l.c, 1.0f);
    }
}
