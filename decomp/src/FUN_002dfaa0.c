/* Hipotese: tratador de golpe; empurra o alvo e, depois de N golpes, cria um efeito. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VE { s16 d; s16 pad; void *(*fn)(); } VE;

typedef struct Tgt { VE *vt; } Tgt;

typedef struct Self {
    VE *vt;                 /* 0x000 */
    char pad4[0x17C];
    s32 f180;               /* 0x180 */
    s32 f184;               /* 0x184 */
    s32 f188;
    s32 f18C;               /* 0x18C */
    s32 f190;               /* 0x190 */
} Self;

typedef struct Src {
    char pad0[0x2C];
    char *name;             /* 0x2C */
} Src;

typedef V3 (*DirFn)(void *);
typedef void (*PushFn)(void *, void *, V3 *);
typedef V3 *(*PosFn)(void *);
typedef Tgt *(*TgtFn)(void *);

extern char D_003E7DF0[];
extern char D_006CC0A8[];
extern struct { Self *p; } D_003F9AB0;

extern s32 lib_strcasecmp(const char *, const char *);
extern void FUN_00182110(Self *);
extern void *FUN_0017b380(u32);
extern void boss_PortalBall_construct(void *, char *);
extern void *boss_Portal_construct(void *, V3 *);

static inline void v3scl(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

#define TARGET(o) (((TgtFn)(o)->vt[35].fn)((char *)(o) + (o)->vt[35].d))
#define DIR(t) (((DirFn)(t)->vt[5].fn)((char *)(t) + (t)->vt[5].d))
#define PUSH(t, s, v) (((PushFn)(t)->vt[6].fn)((char *)(t) + (t)->vt[6].d, (s), (v)))
#define POS(o) (((PosFn)(o)->vt[1].fn)((char *)(o) + (o)->vt[1].d))

void boss_PortalBall_v26(Self *self, s32 flags, Src *src)
{
    V3 v;

    if (self->f180 == 0)
        return;
    if ((flags & 1) || ((flags & 2) && src && lib_strcasecmp(src->name, D_003E7DF0) == 0)) {
        Tgt *t = TARGET(self);

        v = DIR(t);

        v.x = -v.x;
        v.y = -v.y;
        PUSH(t, self, &v);
        if (++self->f190 >= 5) {
            if (self->f18C == 0) {
                FUN_00182110(self);
                boss_PortalBall_construct(FUN_0017b380(0x198), D_006CC0A8);
                self->f18C = 1;
            }
        }
    } else if (flags & 4) {
        if (self->f184 < 3) {
            Tgt *t = TARGET(self);
    
        v = DIR(t);

            v.z = -v.z;
            v3scl(&v, 0.6f);
            PUSH(t, self, &v);
            self->f184++;
        } else if (self->f18C == 0) {
            void *fx;
            FUN_00182110(self);
            fx = FUN_0017b380(0x1A0);
            v = *POS(self);
            boss_Portal_construct(fx, &v);
            self->f18C = 1;
        }
    } else if ((flags & 2) && (Self *)src == D_003F9AB0.p) {
        if (self->f18C == 0) {
            void *fx;
            FUN_00182110(self);
            fx = FUN_0017b380(0x1A0);
            v = *POS(D_003F9AB0.p);
            boss_Portal_construct(fx, &v);
            self->f18C = 1;
        }
    }
}
