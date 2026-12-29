/* FUN_0015f950: quadro do minimapa: marca as posicoes dos jogadores, trata zoom e troca de modo pelo controle,
 * aproxima posicao/tamanho do alvo do modo, junta os atores proximos e desenha com FUN_00177ac8.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F7608, 4");
asm(".extern D_003F7610, 8");

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor Actor;
typedef struct ActorVT {
    char p0[8];
    s16 d;
    s16 i;
    V3 *(*pos)(void *);         /* 0x08 */
} ActorVT;
struct Actor { ActorVT *vt; };

typedef struct Player {
    char p0[0xC];
    f32 health;                 /* 0x0C */
    char p10[0x5C];
    Actor *obj;                 /* 0x6C */
    char p70[0x48];
} Player;                       /* 0xB8 */

typedef struct Pad {
    char p0[0xC];
    s32 held;                   /* 0x0C */
    s32 pressed;                /* 0x10 */
    char p14[0x10];
    f32 ry;                     /* 0x24 */
    char p28[0x10];
} Pad;                          /* 0x38 */

typedef struct Map {
    char p0[0x6C];
    s32 f6C;
    char p70[0x10];
    s32 f80;
} Map;

typedef struct Camera {
    char p0[0x18];
    f32 x, y;                   /* 0x18 */
} Camera;

typedef s32 (*Next)(s32, V3 *, u16 *, s32 *, s32 *, s32 *, f32 *);

extern s32 D_003F6ED0;
extern s8 D_003F6F38;
extern Map *D_003F7368;
extern f32 D_003F7608;
extern s32 D_003F7610[2];
extern const char D_003F7618[];
extern s8 D_003F78BF;
extern s8 D_003F7D52;
extern s32 D_003F85F8;
extern s32 D_003FABA8;
extern s32 D_003FABC8;
extern s32 D_003FABE8[2];
extern s32 D_003FABF4;
extern Camera *D_003FABF8;
extern f32 D_003FAC78;
extern f32 D_003FAC7C;
extern f32 D_003FAC80;
extern f32 D_003FAC84;
extern f32 D_003FAC88;
extern Actor **D_003FAC8C;
extern s32 D_003FAD08[2];
extern const char D_003CDC78[], D_003CDD00[], D_003CDD18[], D_003CDD30[], D_003CDD48[], D_003CDD78[];
extern V2 D_003CE7E8[];
extern f32 D_003CE800[];
extern f32 D_003CE810[];
extern f32 D_003CE820[];
extern V2 D_003CE830[];
extern Pad D_005CE798[];
extern Player D_006C2D60[];

extern s32 FUN_0010a5e8(Camera *);
extern s32 FUN_0010a650(Camera *);
extern s32 FUN_0010a8b0(Camera *);
extern s32 FUN_00148358(const char *);
extern s32 game_is_paused(void);
extern void *lump_get_entry(const char *, const char *, s32);
extern void FUN_00179450(BYREF(V3));
extern s32 FUN_00179850(void);
extern s32 FUN_00179858(Map *, f32);
#ifdef __mips__
extern void automap_draw(Map *, f32, f32, f32, V2 *, Next, s32, f32, f32, f32, f32);
extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
#else /* no EE, inteiros e floats vão em registradores separados, e uma struct por valor vai como ponteiro */
extern void automap_draw(Map *, V2 *, Next, s32, f32, f32, f32, f32, f32, f32);
extern void FUN_00182890(BYREF(V3), BYREF(V3), Actor **, s32);
#define FUN_00177ac8(map, x, y, scale, at, next, yaw, w, h, size, unused) FUN_00177ac8(map, at, next, yaw, x, y, scale, w, h, size)
#define FUN_00182890(lo, hi, list, max) FUN_00182890(BYREF_ARG(*(lo)), BYREF_ARG(*(hi)), list, max)
#endif
extern s64 actor_get_flags(Actor *);
extern s32 FUN_0019a250(void);
extern s32 FUN_001a43f8(void *, void *, f32);
extern signed char player_pad_index(s32);
extern s32 lib_dpcmp(f64, f64);  /* compara doubles */
extern f64 lib_fptodp(f32);       /* float -> double */
extern void debug_print(s32, const char *, ...);
extern s32 func_0015F6C8(s32, V3 *, u16 *, s32 *, s32 *, s32 *, f32 *);

static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline V3 *actor_pos(Actor *a) { return a->vt->pos((char *)a + a->vt->d); }

static inline void approach(f32 *cur, f32 to, f32 eps)
{
    if (*cur != to) {
        f32 d = to - *cur;

        f32 e = eps;
        f32 m = __builtin_fabsf(d);

        if (m < e)
            *cur = to;
        else
            *cur += d * 0.25f;
    }
}

void FUN_0015f950(void)
{
    union { V3 pos; V2 at; } a;
    Actor *list[256];
    Actor *found[256];
    union { V3 lo; V2 at; } b;
    V3 hi;
    Map *map;
    f32 r;

    if (D_003F6ED0)
        return;
    if (D_003F6F38)
        return;
    map = D_003F7368;
    if (!map)
        return;
    if (!D_003F7D52) {
        if (D_003FABC8 < 0)
            return;
        if (!D_006C2D60[D_003FABC8].obj)
            return;
    }
    if (!map->f6C)
        return;
    if (!map->f80)
        return;
    {
    s32 i;
    for (i = 0; i < D_003F85F8; i++) {
        if (D_006C2D60[i].obj) {
            a.pos = *actor_pos(D_006C2D60[i].obj);
            FUN_00179450(BYREF_ARG(a.pos));
        }
    }
    }
    if (D_003F78BF)
        return;
    if (!game_is_paused()) {
        s32 i;
        for (i = 0; i < D_003FABF4; i++) {
            s32 p = player_pad_index(D_003FABE8[i]);

            if (D_005CE798[p].pressed & D_003FAD08[i])
                D_003F7610[i] = 1;
            if (D_005CE798[p].held & D_003FAD08[i]) {
                if (lib_dpcmp(lib_fptodp(D_005CE798[i].ry), 0.9) > 0) {
                    D_003F7610[i] = 0;
                    D_003F7608 /= 1.01f;
                }
                if (lib_dpcmp(lib_fptodp(D_005CE798[p].ry), -0.9) < 0) {
                    D_003F7610[i] = 0;
                    D_003F7608 *= 1.01f;
                }
                if (lib_dpcmp(lib_fptodp(D_003F7608), 2.0) > 0)
                    D_003F7608 = 2.0f;
                if (lib_dpcmp(lib_fptodp(D_003F7608), 0.5) < 0)
                    D_003F7608 = 0.5f;
            }
            if (D_003F7610[i] && !(D_005CE798[p].held & D_003FAD08[i])) {
                D_003FABA8 = (D_003FABA8 + 1) % 3;
                if (D_003FABA8 == 0)
                    FUN_001a43f8(lump_get_entry(D_003F7618, D_003CDD00, 1), 0, 1.0f);
                else if (D_003FABA8 == 1)
                    FUN_001a43f8(lump_get_entry(D_003F7618, D_003CDD18, 1), 0, 1.0f);
                else
                    FUN_001a43f8(lump_get_entry(D_003F7618, D_003CDD30, 1), 0, 1.0f);
                D_003F7610[i] = 0;
            }
        }
    }
    if (FUN_0019a250())
        return;
    if (FUN_00148358(D_003CDC78))
        return;
    if (FUN_0010a8b0(D_003FABF8))
        return;
    approach(&D_003FAC7C, D_003CE7E8[D_003FABA8].x, 0.005f);
    approach(&D_003FAC80, D_003CE7E8[D_003FABA8].y, 0.005f);
    approach(&D_003FAC78, D_003CE800[D_003FABA8], 0.002f);
    approach(&D_003FAC84, D_003CE830[D_003FABA8].x, 0.002f);
    approach(&D_003FAC88, D_003CE830[D_003FABA8].y, 0.002f);
    if (FUN_0010a650(D_003FABF8) < 0) {
        debug_print(2, D_003CDD48, FUN_0010a650(D_003FABF8));
        return;
    }
    if (D_006C2D60[FUN_0010a650(D_003FABF8)].health < 0.0f || !D_006C2D60[FUN_0010a650(D_003FABF8)].obj) {
        debug_print(2, D_003CDD78);
        return;
    }
    v2_set(&a.at, 0.0f, 0.0f);
    a.at.x = D_003FABF8->x;
    a.at.y = D_003FABF8->y;
    r = 960.0f;
    D_003FAC8C = list;
    if (FUN_00179858(D_003F7368, D_003FAC84)) {
        s32 n;
        V3 *lo;

        if (FUN_00179850())
            r = 3840.0f;
        n = 0;
        v3_set(&b.lo, a.at.x - r, a.at.y - r, actor_pos(D_006C2D60[FUN_0010a650(D_003FABF8)].obj)->z - r);
        lo = &b.lo;
        v3_set(&hi, a.at.x + r, a.at.y + r, actor_pos(D_006C2D60[FUN_0010a650(D_003FABF8)].obj)->z + r);
        FUN_00182890(lo, &hi, list, 256);
        {
            s32 i;
            for (i = 0; list[i]; i++) {
                if (!(actor_get_flags(list[i]) & 0x100000))
                    found[n++] = list[i];
            }
        }
        {
            s32 i;
            for (i = 0; i < 2; i++) {
                if (D_006C2D60[i].obj)
                    found[n++] = D_006C2D60[i].obj;
            }
        }
        {
            s32 i;
            for (i = 0; i < n; i++)
                list[i] = found[i];
        }
        list[n] = 0;
    }
    {
        s32 mode = D_003FABA8;
        f32 *h = &D_003CE820[mode];
        f32 *w = &D_003CE810[mode];
        f32 scale = D_003FAC78 * D_003F7608;

        b.at = a.at;
        automap_draw(D_003F7368, D_003FAC7C, D_003FAC80, scale, &b.at, func_0015F6C8, FUN_0010a5e8(D_003FABF8), D_003FAC84, D_003FAC88, *h, *w);
    }
}
