/* FUN_001916d0: atualiza um emissor de particulas: decide quantas emitir neste quadro (taxa por quadro ou a cada
 * N quadros, com liga/desliga sorteado) e, para cada uma, sorteia posicao e direcao e chama FUN_0018b7e0. O
 * corpo do laco e irmao da FUN_00191298. Nomes de campos sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Emit {
    char pad0[0x11];
    s8 rate;            /* 0x11 > 0: por quadro; < 0: uma a cada -rate quadros */
    s16 px, py, pz;     /* 0x12 deslocamento da posicao */
    s16 dx, dy, dz;     /* 0x18 direcao base */
    s16 rotZ, rotY;     /* 0x1E angulos da matriz da posicao */
    u16 sx, sy, sz;     /* 0x22 caixa de dispersao */
    s16 speed;          /* 0x28 variacao de velocidade */
    s16 spread;         /* 0x2A abertura do cone */
    s32 offTime;        /* 0x2C */
    s32 onTime;         /* 0x30 */
    u8 flags;           /* 0x34 */
    char pad35[3];
    s32 next;           /* 0x38 quadro da proxima troca */
    s8 on;              /* 0x3C */
} Emit;

extern struct { u32 s; } D_003F7278;
extern f32 sqrtf(f32);
extern void lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern V3 *FUN_00142640(V3 *, Mat34 *, V3 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);

/* Direção nula: no EE 1/0 dá o maior float, e zero vezes ele é zero; com infinito daria NaN. */
#ifdef __mips__
#define INVERSE(x) (1.0f / (x))
#else
static inline f32 INVERSE(f32 x) { return x != 0.0f ? 1.0f / x : 3.4028235e38f; }
#endif

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline f32 rndf(void)
{
    return (f32) (s32) rnd() * 0.000015258789f;
}

static inline void mzero(Mat34 *m)
{
    lib_memset(m, 0, 0x30);
}

void emitter_update(BYREF_PARAM(V3, pos), void *who, Emit *e, s32 time, s16 ang, s32 flipX, s32 flipY, s32 swap)
{ BYREF_LOCAL(V3, pos)
    V3 v;
    Mat34 m;
    V3 d;
    V3 n;
    V3 w;
    V3 u;
    Mat34 m2;
    Mat34 m3;
    f32 k, r, c, s;
    s32 count = 1, i;

    if (e->rate > 0)
        count = e->rate;
    else if (e->rate == 0)
        count = 0;
    else if (time % __builtin_abs(e->rate) != 0)
        return;

    if (e->next < time) {
        if (e->offTime == 0) {
            e->on = 1;
        } else {
            if (e->on)
                e->next = (s32) ((f32) (time + e->onTime) + (rndf() - 0.5f) * (f32) e->onTime);
            else
                e->next = (s32) ((f32) (time + e->offTime) + (rndf() - 0.5f) * (f32) e->offTime);
            e->on = !e->on;
        }
    }
    if (!e->on)
        return;

    for (i = 0; i < count; i++) {
        v.x = (rndf() - 0.5f) * (f32) e->sx;
        v.y = (rndf() - 0.5f) * (f32) e->sy;
        v.z = (rndf() - 0.5f) * (f32) e->sz;
        mzero(&m);
        FUN_00140fb0(&m);
        FUN_00141bf0(&m, 2, e->rotZ + ang);
        FUN_00141bf0(&m, 1, e->rotY);
        FUN_00142640(&v, &m, &v);
        c = FUN_00142c98(ang);
        s = FUN_00142d50(ang);
        v.x += (f32) e->px * c + (f32) e->py * s;
        s = FUN_00142d50(ang);
        c = FUN_00142c98(ang);
        v.y += (f32) e->px * -s + (f32) e->py * c;
        v.z += (f32) e->pz;
        if (flipX)
            v.x = -v.x;
        if (flipY)
            v.y = -v.y;
        if (swap) {
            f32 t = v.x;
            v.x = v.y;
            v.y = t;
        }
        v.x += pos.x;
        v.y += pos.y;
        v.z += pos.z;

        d.x = (f32) e->dx;
        d.y = (f32) e->dy;
        d.z = (f32) e->dz;
        n = d;
        k = INVERSE(sqrtf(n.x * n.x + n.y * n.y + n.z * n.z));
        n.y *= k;
        n.z *= k;
        n.x *= k;
        r = rndf() - 0.5f;
        u.x = n.x * r;
        u.y = n.y * r;
        u.z = n.z * r;
        w.x = u.x * (f32) e->speed;
        w.y = u.y * (f32) e->speed;
        w.z = u.z * (f32) e->speed;
        d.x += w.x;
        d.y += w.y;
        d.z += w.z;

        mzero(&m2);
        FUN_00140fb0(&m2);
        FUN_00141bf0(&m2, 2, rnd());
        FUN_00141bf0(&m2, 1, (s32) (rndf() * (f32) e->spread));
        FUN_00142640(&d, &m2, &d);
        if (e->flags & 1) {
            mzero(&m3);
            FUN_00140fb0(&m3);
            FUN_00141bf0(&m3, 2, 0);
            FUN_00141bf0(&m3, 1, e->rotY);
            FUN_00142640(&d, &m3, &d);
        } else if (e->flags & 2) {
            mzero(&m3);
            FUN_00140fb0(&m3);
            FUN_00141bf0(&m3, 2, e->rotZ);
            FUN_00141bf0(&m3, 1, e->rotY);
            FUN_00142640(&d, &m3, &d);
        } else {
            FUN_00142640(&d, &m, &d);
            if (flipX)
                d.x = -d.x;
            if (flipY)
                d.y = -d.y;
            if (swap) {
                f32 t = d.x;
                d.x = d.y;
                d.y = t;
            }
        }
        particle_add(who, &v, &d, 0.0f);
    }
}
