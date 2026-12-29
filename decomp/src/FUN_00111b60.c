/* FUN_00111b60: item coletavel por quadro: escala que cresce, particulas em volta e coleta pelos jogadores.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Any { VE *vt; } Any;

typedef struct Glow {
    char p0[0x1C];
    f32 sx;             /* 0x1C */
    f32 ix;             /* 0x20 */
    f32 sy;             /* 0x24 */
    f32 iy;             /* 0x28 */
} Glow;

typedef struct Anim { char p0[6]; u16 flags; char p8[0x20]; } Anim;

typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0x84];
    s8 taken;           /* 0x88 */
    char p89[3];
    f32 t;              /* 0x8C */
    f32 scale;          /* 0x90 */
    f32 wave;           /* 0x94 */
    f32 time;           /* 0x98 */
    s32 frame;          /* 0x9C */
    Glow glow;          /* 0xA0 */
    char pCC[0x10];
    Anim anim;          /* 0xDC */
    s32 f104;           /* 0x104 */
} Self;

typedef struct Msg { Self *o; f32 k; V3 v; u16 h; s32 n; } Msg;
typedef struct Hero { VE *vt; char p4[0x780]; s32 state; } Hero;
typedef struct Player { char p0[0x6C]; Hero *obj; char p70[0x48]; } Player;

#define VENT(o, n) (&((Any *)(o))->vt[n])

extern f32 sqrtf(f32);
extern void FUN_00258758(void *, Msg *);
extern s32 FUN_00181f50(void *, s32);
extern s16 FUN_00106c80(Anim *, V3 *, s32, s32);
extern void FUN_001731d0(Glow *);
extern f32 FUN_00141158(f32 t, f32 p0, f32 p1, f32 m0, f32 m1);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(void *);
extern u32 FUN_00188c60(void *);
extern void FUN_00188d68(V3 *, void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_00112788(void *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001c93f8(s32, V3 *, s32, s32, s32);
extern void save_checkpoint(s32);
extern void *level_script_get(void);
extern Any *FUN_00380ef8(void *);
extern void *FUN_00253db8(void *);

extern s32 D_003FABF4;
extern s32 D_003FABE8[2];
extern s32 D_003FABCC;
extern s32 D_003F85F8;
extern s32 D_003FABE0;
extern Player D_006C2D60[];
extern char D_004C0148[];
extern char D_003F6E70[];
extern char D_003C9DD0[];
extern char D_003C9DE8[];

static inline V3 *getpos(void *o)
{
    VE *e = VENT(o, 1);

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void vzero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}
static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void v3_scale(V3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}
static inline void v2_scale(V2 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
}
static inline void glow_scale(Glow *g, f32 s)
{
    f32 i = 1.0f / (s * s);

    g->sy = s;
    g->sx = s;
    g->ix = i;
    g->iy = i;
}

void CheckPoint_v23(Self *self)
{
    Msg msg;
    V3 a;
    V3 pos;
    V3 vel;
    V2 dir;
    V3 tmp;
    V3 off;
    V3 *mv;
    s32 i;
    s32 far;

    msg.o = self;
    msg.k = 1.0f;
    mv = &msg.v;
    vzero(mv);
    msg.h = 0;
    msg.n = 0;
    FUN_00258758(self, &msg);
    if (!FUN_00181f50(self, 600)) {
        self->f104 = 1;
        return;
    }
    if (self->taken) {
        a = *getpos(self);
        FUN_00106c80(&self->anim, &a, 0, 0);
        if (self->anim.flags & 0x80) {
            if (self->time == 0.0f)
                FUN_001731d0(&self->glow);
            self->time += 1.0f / 60.0f;
        }
        {
            f32 t = self->time / 0.743981004f;

            self->t = t;
            if (t > 1.0f)
                self->t = 1.0f;
        }
        self->scale = FUN_00141158(self->t, 0.0f, 1.0f, 2.5f, 0.25f);
        if (self->anim.flags & 0x80) {
            f32 hi;
            f32 lo;

            self->wave = FUN_00142d50(self->frame * 0x2FD);
            self->frame++;
            glow_scale(&self->glow, self->scale * (self->wave * 8.0f + 85.0f));
            v3_set(&pos, 0.0f, 0.0f, 0.0f);
            v3_set(&vel, 0.0f, 0.0f, 0.0f);
            dir.x = 0.0f;
            dir.y = 0.0f;
            lo = self->scale * 0.603986979f;
            hi = self->scale * 12.4826851f;
            for (i = 0; i < 10; i++) {
                f32 h = FUN_00188c88(self);
                f32 rad = lo + (hi - lo) * h;
                V3 *o;

                dir.x = FUN_00188c88(self) - 0.5f;
                dir.y = FUN_00188c88(self) - 0.5f;
                v2_scale(&dir, 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y));
                o = getpos(self);
                v3_set(&off, dir.x * rad * FUN_00188c88(self), dir.y * rad * FUN_00188c88(self),
                       self->scale * (h * 67.5173187f) + 44.6864281f);
                v3_add(&tmp, o, &off);
                pos = tmp;
                FUN_00188d68(&tmp, self);
                vel = tmp;
                v3_scale(&vel, 1.0f / sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z));
                v3_scale(&vel, 7.6237402f);
                particle_add(D_004C0148, &pos, &vel, 0.0f);
            }
        }
    }
    far = 1;
    for (i = 0; i < D_003FABF4; i++) {
        V3 *p = getpos(self);
        V3 *q = getpos(D_006C2D60[D_003FABE8[i]].obj);
        f32 len;

        v3_sub(&a, p, q);
        len = sqrtf(a.x * a.x + a.y * a.y);
        if (len < 180.0f)
            far = 0;
        if (len < 120.0f) {
            if (!self->taken) {
                FUN_00112788(self);
                self->taken = 1;
                self->time = self->t = self->scale = 0.0f;
                FUN_001a43f8(lump_get_entry(D_003F6E70, D_003C9DD0, 1), 0, 1.0f);
            }
            if (D_003FABCC != D_003F85F8) {
                s32 other = D_003FABE0 ^ 1;
                Hero *hero = D_006C2D60[other].obj;

                if (!hero || hero->state == 12) {
                    a = *getpos(self);
                    FUN_001c93f8(other, &a, (s16)FUN_00188c60(self), 3, 6);
                }
            }
            if (self->f104) {
                save_checkpoint(1);
                {
                    Any *m = FUN_00380ef8(level_script_get());
                    VE *e = VENT(m, 2);
                    char *s = (char *)m + e->d;

                    ((void (*)(void *, void *))e->f)(s, FUN_00253db8(self));
                }
                {
                    Any *m = FUN_00380ef8(level_script_get());
                    VE *e = VENT(m, 4);

                    ((void (*)(void *, char *))e->f)((char *)m + e->d, D_003C9DE8);
                }
                self->f104 = 0;
            }
        }
    }
    if (far)
        self->f104 = 1;
}
