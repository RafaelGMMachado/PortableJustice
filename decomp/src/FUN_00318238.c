/* FUN_00318238: desenha o efeito do objeto e solta quatro brilhos presos a nos (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct Sub {
    VE *vt;
} Sub;

typedef struct Self {
    VE *vt;             /* 0x000 */
    char pad4[0x5C];
    char spr[0xEC];     /* 0x060 */
    f32 f14C[4];        /* 0x14C */
    char pad15C[0x88];
    char mtx[0x38];     /* 0x1E4 */
    Sub sub21C;         /* 0x21C */
} Self;

typedef V3 *(*PosFn)(void *);
typedef void *(*PtrFn)(void *);

extern struct { u32 v; } D_003FAA5C;
extern struct { u32 v; } D_003FAC0C;

extern void FUN_00259510(Self *, void *);
extern void *StandardModel_v2(void *);
extern void *StandardModel_v4(void *);
extern s32 StandardModel_v6(void *);
extern void gs_send_registers(void *, void *, s32, V3 *, void *, void *, s32, s32, s32);
extern void FUN_00259790(Self *, s32, V3 *, V3 *);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, u32, s32, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_addto(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void *sub_get(Sub *o)
{
    return ((PtrFn)o->vt[11].fn)((char *)o + o->vt[11].delta);
}

/* Desvanece ate 6800 e volta a 10000. */
static inline void fade(f32 *x) { *x = (*x <= 6800.0f) ? 10000.0f : *x - 100.0f; }

/* Barreiras vazias: so prendem a ordem das instrucoes no compilador original. */
#ifdef __mips__
#define BARREIRA __asm__ volatile("")
#define SEGURA(w) __asm__("" : "=f"(w) : "0"(w) : "memory")
#else
#define BARREIRA
#define SEGURA(w)
#endif

void boss_DoomsdayCloner_v24(Self *self)
{
    char *spr = self->spr;
    char *mtx = self->mtx;
    V3 p;
    s32 i;

    FUN_00259510(self, mtx);
    {
        void *anim = StandardModel_v2(spr);
        void *tex = StandardModel_v4(spr);

        p = *((PosFn)self->vt[1].fn)((char *)self + self->vt[1].delta);
        {
            void *skin = sub_get(&self->sub21C);
            s32 frame = StandardModel_v6(spr);

            gs_send_registers(anim, tex, 0, &p, mtx, skin, frame, 0, 0);
        }
    }
    BARREIRA;
    for (i = 24; i < 28; i++) {
        V3 off;
        f32 *t;

        v3_set(&p, 0.0f, 0.0f, 0.0f);
        v3_set(&off, 0.0f, 0.0f, 0.0f);
        FUN_00259790(self, i, &p, &off);
        v3_addto(&p, &off);
        t = self->f14C;
        {
            f32 *u = (f32 *)((char *)t + (i - 24) * 4);

            fade(u);
        }
        {
            f32 *u = (f32 *)((char *)t + (i - 24) * 4);
            f32 v = 10.0f;
            f32 w = *u;

            BARREIRA;
            SEGURA(w);
            face_sprite_add(&p, v, w, 0xFF, 0, 0, 0x92, D_003FAA5C.v, 0, 2);
        }
        face_sprite_add(&p, 10.0f, 10000.0f, 0xEF, 0xFA, 0x51, 0x92, D_003FAC0C.v, 0, 2);
    }
}
