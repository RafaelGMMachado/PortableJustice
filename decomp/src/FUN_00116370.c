/* Thread da tela de carregamento: anima a capa sobre o fundo ate D_003F6F39. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F6F39, 1");
asm(".extern D_003F6ED4, 4");
asm(".extern D_003F6F08, 4");
asm(".extern D_003F6F30, 4");
asm(".extern D_003F6F3C, 4");
asm(".extern D_003F6F40, 4");
asm(".extern D_003F7584, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { f32 m[3][4]; } Mat34;
typedef struct { f32 m[4][4]; } Proj;
typedef struct VEnt { s16 delta; s16 pad; void (*fn)(); } VEnt;
typedef void (*UpdFn)(void *, s32, f32, f32, f32);
typedef void (*DelFn)(void *, s32);
typedef struct Cape {
    char p0[0x300];
    Mat34 m;
    char p330[0x390 - 0x330];
    V3 pos;
    char p39C[4];
    s32 f3A0;
    s32 f3A4;
    char p3A8[0x3D0 - 0x3A8];
    VEnt *vt;
} Cape;
typedef struct Pad { u16 buttons; u16 h2; u8 b4[4]; } Pad;
typedef struct Img { s16 w, h; } Img;

extern volatile s8 D_003F6F39;
extern struct { s32 n; } D_003F6ED4;
extern f32 D_003F6F08;
extern s32 D_003F6F30;
extern volatile s32 D_003F6F3C;
extern Cape *D_003F6F40;
extern s32 D_003F7584;
extern s8 D_003FAF90[2];
extern struct { s32 n; } D_003FA980;
extern Img *volatile D_003FA984;
extern Img *volatile D_003FA988;
extern Img *volatile D_003FA98C;
extern u16 D_003A5210[];

extern void FUN_00147c78(s32);
extern void lib_memset(void *, s32, s32);
extern void FUN_00115b20(void *, const V3 *, const V3 *, f32);
extern void FUN_0011a368(void);
extern void FUN_00147c80(u32, s32);
extern void pad_read(s32, Pad *);
extern void FUN_00115908(u16 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void FUN_00115e18(s32, s32, s32, V3 *, Mat34 *, Proj *);
extern void FUN_0014d408(s32);
extern s32 screen_width(void);
extern s32 FUN_0014f820(void);
extern void FUN_001b3450(Img *, s32, s32, s32, u32);
extern void display_end_frame(s32, s32);
extern void FUN_0034f158(s32);
extern void heap_release(void *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_scale(V3 *r, V3 *v, f32 s)
{
    v3_set(r, v->x * s, v->y * s, v->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_approach(V3 *c, V3 *t)
{
    c->x += (t->x - c->x) * 0.1f;
    c->y += (t->y - c->y) * 0.1f;
}
static inline void clear_proj(Proj *p)
{
    lib_memset(p, 0, sizeof(*p));
}

static inline void cape_update(Cape *c, f32 dt)
{
    VEnt *e = &c->vt[4];

    ((UpdFn)e->fn)((char *)c + e->delta, 0, dt, dt, 0.5f);
}

void FUN_00116370(void)
{
    V3 eye;
    V3 at;
    Pad pad;
    Proj proj;
    V3 tab[4];
    s32 n;

    FUN_00147c78(4);
    v3_set(&eye, 0.0f, -59.0f, -36.0f);
    v3_set(&at, 0.0f, 1.0f, 0.0f);
    clear_proj(&proj);
    FUN_00115b20(&proj, &eye, &at, 1.0f);
    {
        V3 *p = tab;
        V3 *q;              /* separado de p: o jogo usa outro registrador */

        v3_set(p, 0.3f, -0.25f, 0.0f);
        q = &tab[1];
        v3_set(q, 0.37f, -0.3f, 0.0f);
        q = &tab[2];
        v3_set(q, -0.25f, -0.25f, 0.0f);
        q = &tab[3];
        v3_set(q, -0.32f, -0.3f, 0.0f);
    }
    if (D_003F6ED4.n == 0) {
        D_003F6F40->pos = tab[0];
        for (n = 0; n < 50; n++)
            cape_update(D_003F6F40, 1.0f / 60.0f);
    }
    FUN_0011a368();
    while (!D_003F6F39) {
        FUN_00147c80(0x80000000, 0);
        if (D_003F6ED4.n == 0) {
            V3 sum;
            union {
                struct { V3 a __attribute__((aligned(16))); V3 ac __attribute__((aligned(16))); V3 b __attribute__((aligned(16))); V3 bc __attribute__((aligned(16))); } l;
                struct { Mat34 m; V3 pad __attribute__((aligned(16))); V3 zero __attribute__((aligned(16))); } c;
            } fr;
            s32 i;
            f32 t;

            pad_read(D_003FAF90[0], &pad);
            if (pad.buttons & 0x40)
                D_003F6F3C = 0;
            cape_update(D_003F6F40, 1.0f / 60.0f);
            t = (f32)(0x7F - pad.b4[1]) / 127.0f;
            i = pad.b4[0] < 0x97; i *= 2;
            t = t * t;
            {
                fr.l.ac = *(V3 *)(i * sizeof(V3) + (__SIZE_TYPE__)tab);
                v3_scale(&fr.l.a, &fr.l.ac, 1.0f - t);
                fr.l.bc = (&tab[1])[i];
                v3_scale(&fr.l.b, &fr.l.bc, t);
                v3_add(&sum, &fr.l.a, &fr.l.b);
                v3_approach(&D_003F6F40->pos, &sum);
            }
            FUN_00115908(D_003A5210);
            {
                s32 x;

                fr.c.m = D_003F6F40->m;
                FUN_00141bf0(&fr.c.m, 0, -0x8000);
                {
                    s32 a = D_003F6F40->f3A0;
                    s32 b = D_003F6F40->f3A4;
                fr.c.zero.x = 0.0f;
                fr.c.zero.y = 0.0f;
                fr.c.zero.z = 0.0f;
                    FUN_00115e18(a, b, 1, &fr.c.zero, &fr.c.m, &proj);
                }
                FUN_0014d408(D_003F7584);
                x = (screen_width() - D_003FA98C->w) / 2;
                if (D_003F6F08 < 75.0f)
                    D_003F6F08 += 2.5f;
                if (D_003F6F08 > 75.0f)
                    D_003F6F08 = 75.0f;
                {
                    s32 s = FUN_0014f820() * 1.5f;

                    FUN_001b3450(D_003FA98C, x, D_003FA980.n - s - 2, 5,
                                 ((s32)D_003F6F08 << 24) | 0x808080);
                }
            }
        }
        display_end_frame(0, 0);
        FUN_0034f158(0x2AF8);
        D_003F6F30++;
    }
    if (D_003F6ED4.n == 0) {
        if (D_003F6F40 != 0) {
            VEnt *e = &D_003F6F40->vt[2];

            ((DelFn)e->fn)((char *)D_003F6F40 + e->delta, 3);
        }
        D_003F6F40 = 0;
        heap_release(D_003FA984);
        heap_release(D_003FA988);
        heap_release(D_003FA98C);
    }
    FUN_00147c78(1);
}
