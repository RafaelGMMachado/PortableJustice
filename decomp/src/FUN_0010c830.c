/* Calcula o ponto que a câmera deve seguir a partir das posições dos heróis (caixa envolvente no espaço da
   câmera) e o afastamento entre eles. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

extern float sqrtf(float);
extern float fabsf(float);

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VE { s16 delta; s16 index; void *fn; } VE;

typedef struct Actor {
    VE *vt;
} Actor;

typedef struct Hero {
    char pad0[0xC];
    f32 life;             /* 0x0C */
    char pad10[0x5C];
    Actor *actor;         /* 0x6C */
    char pad70[0x48];
} Hero;

typedef struct Camera {
    char pad0[0x48];
    s32 force;            /* 0x48 */
    char pad4C[0x70];
    f32 limA;             /* 0xBC */
    f32 limB;             /* 0xC0 */
    f32 spread;           /* 0xC4 */
    char padC8[0x24];
    f32 height;           /* 0xEC */
    char padF0;
    u8 leader;            /* 0xF1 */
} Camera;

extern s32 D_003FABF4[1];       /* array: as escritas em out podem ser o mesmo endereco, por isso o jogo rele */
extern s32 D_003FABF0;
extern s32 D_003FABE8[2];
/* tamanho <= 8 B: o acesso sai pela macro do montador, como no original */
extern s32 D_003FABE0[2];
extern s8 D_003FAE29;
extern Hero D_006C2D60[];
extern f32 D_006BC800[];
extern V3 D_006BC8F0;
extern char D_003C9A60[];

extern void debug_print(s32 level, char *msg);
extern s32 player_is_present(s32 id);
extern void FUN_00142640(V3 *out, f32 *mat, V3 *in);
extern void FUN_00142880(V3 *out, f32 *mat, V3 *in);

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 *hero_pos(s32 id)
{
    Actor *a = D_006C2D60[id].actor;
    VE *e = &a->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)a + e->delta);
}

s32 camera_find_target(Camera *c, V3 *out)
{
    s32 i;
    s32 *ids;
    V3 sum;
    V3 pts[2];

    if (D_003FABF4[0] == 0) {
        debug_print(2, D_003C9A60);
        return 0;
    }
    for (i = 0; i < D_003FABF0; i++) {
        if (player_is_present(D_003FABE8[i]) && D_006C2D60[D_003FABE8[i]].life != 0.0f &&
            D_006C2D60[D_003FABE8[i]].actor != 0)
            break;
    }
    ids = D_003FABE8;
    c->leader = ids[i];
    if (c->force == 0 || D_003FAE29 != 0) {
        f32 zmax, zmin;
        s32 minx, miny, maxx, maxy;
        f32 dx, dy;

        v3_set(&sum, 0.0f, 0.0f, 0.0f);
        {
            V3 *p = pts;
            s32 n = 1;

            do {
                v3_set(p, 0.0f, 0.0f, 0.0f);
                p++;
                n--;
            } while (n != -1);
        }
        zmax = -100000.0f;
        zmin = 100000.0f;
        for (i = 0; i < D_003FABF4[0]; i++) {
            V3 pos = *hero_pos(ids[i]);

            FUN_00142640(&pts[i], D_006BC800, &pos);
            pts[i].x /= pts[i].z;
            pts[i].y /= pts[i].z;
            if (pts[i].z < zmin)
                zmin = pts[i].z;
            if (zmax < pts[i].z)
                zmax = pts[i].z;
        }
        minx = miny = maxx = maxy = 0;
        for (i = 1; i < D_003FABF4[0]; i++) {
            if (pts[i].x < pts[minx].x)
                minx = i;
            if (pts[i].y < pts[miny].y)
                miny = i;
            if (pts[maxx].x < pts[i].x)
                maxx = i;
            if (pts[maxy].y < pts[i].y)
                maxy = i;
        }
        sum.z = (zmax + zmin) * 0.5f;
        sum.x = (pts[minx].x + pts[maxx].x) * 0.5f * sum.z;
        sum.y = (pts[miny].y + pts[maxy].y) * 0.5f * sum.z;
        dx = fmin_(1.0f, fabsf(pts[minx].x - pts[maxx].x));
        dy = fmin_(1.0f, fabsf(pts[miny].y - pts[maxy].y));
        c->limA = dx;
        c->limB = dy;
        c->spread = fmin_(1.0f, sqrtf(dx * dx + dy * dy));
        FUN_00142880(out, D_006BC800, &sum);
        out->x += D_006BC8F0.x;
        out->y += D_006BC8F0.y;
        out->z += D_006BC8F0.z;
        out->z += c->height;
    } else {
        s32 j;
        f32 maxd;
        f32 t;

        out->x = out->y = out->z = 0.0f;
        for (i = 0; i < D_003FABF4[0]; i++) {
            out->x += hero_pos(ids[i])->x;
            out->y += hero_pos(ids[i])->y;
            out->z += hero_pos(ids[i])->z;
        }
        out->x /= D_003FABF4[0];
        out->y /= D_003FABF4[0];
        out->z /= D_003FABF4[0];
        out->z += c->height;
        maxd = 0.0f;
        for (j = 1; j < D_003FABF4[0]; j++) {
            f32 x, y, d;

            sum = *hero_pos(D_003FABE0[j]);
            pts[0] = *hero_pos(D_003FABE0[0]);
            x = sum.x - pts[0].x;
            y = sum.y - pts[0].y;
            d = sqrtf(x * x + y * y);
            if (maxd < d)
                maxd = d;
        }
        t = fmin_(1.0f, maxd / 480.0f);
        c->limA = c->limB = t;
        c->spread = fmin_(1.0f, sqrtf(t * t + t * t));
    }
    return 1;
}
