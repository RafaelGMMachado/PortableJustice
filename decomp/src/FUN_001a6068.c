/* FUN_001a6068: passo da tela com os dois personagens: espera os dois objetos carregarem, guarda e ajusta a capa,
 * escolhe as animacoes e a camera; ao sair (D_003F8054) restaura tudo. Devolve 0 quando terminou.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8050, 4");
asm(".extern D_003F8054, 1");
asm(".extern D_003F8055, 1");
asm(".extern D_003F8064, 4");
asm(".extern D_003F8038, 8");
asm(".extern D_003F8040, 8");
asm(".extern D_003F8048, 8");
asm(".extern D_003F8060, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Cape {
    char pad0[0x390];
    V3 v390;                /* 0x390 */
    char pad39c[0x1C];
    f32 f3b8;               /* 0x3B8 */
} Cape;

typedef struct Sub { struct SubVt *vt; } Sub;
struct SubVt { char pad[0x40]; s16 d; s16 pad2; s32 (*f)(void *); };

typedef struct Obj Obj;
struct ObjVt { char pad[0x138]; s16 d; s16 pad2; Sub *(*f)(void *); };
struct Obj {
    struct ObjVt *vt;       /* 0x000 */
    u16 h4;                 /* 0x004 */
    char pad6[0xA];
    u8 b10;                 /* 0x010 */
    char pad11[0x5B];
    s32 f6c;                /* 0x06C */
    char pad70[0x1F0];
    void **f260;            /* 0x260 */
    char pad264[0x238];
    Cape *cape;             /* 0x49C */
    char pad4a0[0x2DC];
    void *f77c;             /* 0x77C */
};

typedef struct Hero { s32 kind; char pad4[0x64]; s8 b68; char pad69[3]; Obj *obj; char pad70[0x48]; } Hero;
typedef struct Saved { V3 v; u16 h; f32 f; } Saved;
typedef struct Pool { char c[0x28]; } Pool;
typedef struct Pair { s32 a; void *b; } Pair;

extern Hero D_006C2D60[];
extern Saved D_0069DE28[];
extern s64 D_0069DE50[];
extern Pool D_0069DDC0[];
extern void *D_003F8038[2], *D_003F8040[2], *D_003F8048[2];
extern s16 D_003F8060[2];
extern s32 D_003F8050, D_003F8058, D_003F8064, D_003F7870, D_003FABF0, D_003FA0FC;
extern s8 D_003F8054, D_003F8055, D_003F8534, D_003F7D90, D_003F78BF;
extern void *D_003F6EFC;
extern char *D_003FA1D4;
extern char D_003D3920[], D_003D3930[], D_003D3940[], D_003D3950[], D_003D3960[];

extern s32 FUN_00169c70(s32);
extern Pair *lump_find_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern s32 FUN_001c0210(s32);
extern void FUN_00113170(Cape *, f32);
extern void FUN_00112e30(Cape *);
extern s64 FUN_0017d9b0(void *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00106570(Pool *);
extern void *FUN_00106a88(f32, Pool *, void *, s32);
extern void FUN_00106ca8(Pool *);
extern void FUN_001a5f60(void);
extern void lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void world_set_view(V3 *, Mat34 *);
extern void FUN_001b36c0(void);
extern void FUN_0032ff88(s32);
extern void FUN_00172d10(void);
extern void FUN_00117160(s32, s32);
extern void FUN_00330328(void);
extern void texture_buffer_realloc(void);
extern void FUN_001a5f88(void);
extern void FUN_001a6770(void);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void mzero(Mat34 *m)
{
    lib_memset(m, 0, 0x30);
}
static inline s32 ready(void)
{
    return FUN_00169c70(0x20) == 0x80;
}

s32 two_hero_scene_update(void)
{
    s32 i, j;

    if (D_003F8050 != 0) {
        V3 t;
        Mat34 m;

        if (FUN_00169c70(0x20) != 0x80)
            goto end;
        if (D_006C2D60[0].obj == 0 || D_006C2D60[1].obj == 0)
            goto end;
        D_003F7870 = 1;
        D_003F8534 = 0;
        D_003F7D90 = 0;
        if (D_003F8055++ < 3)
            goto end;
        FUN_001a43f8(lump_find_entry(D_003F6EFC, D_003FA1D4, 1)->b, 0, 1.0f);
        for (i = 0; i < 2; i++) {
            Obj *o;
            s32 kind;

            D_003F8040[i] = 0;
            D_003F8048[i] = 0;
            o = D_006C2D60[i].obj;
            kind = D_006C2D60[i].kind;
            if (o->cape) {
                D_0069DE28[i].v = o->cape->v390;
                D_0069DE28[i].f = o->cape->f3b8;
                if (kind == 0 && FUN_001c0210(0) == 3) {
                    FUN_00113170(o->cape, D_0069DE28[i].f);
                    v3_set(&t, 0.14f, 0.14f, 0.14f);
                    o->cape->v390 = t;
                } else if (kind == 2) {
                    FUN_00113170(o->cape, D_0069DE28[i].f + 0.95f);
                    v3_set(&t, 0.18f, 0.18f, 0.18f);
                    o->cape->v390 = t;
                } else if (kind == 12) {
                    FUN_00113170(o->cape, D_0069DE28[i].f + 0.45f);
                    v3_set(&t, 0.05f, 0.24f, 0.2f);
                    o->cape->v390 = t;
                } else {
                    FUN_00113170(o->cape, D_0069DE28[i].f + 0.45f);
                    v3_set(&t, 0.14f, 0.14f, 0.14f);
                    o->cape->v390 = t;
                }
                FUN_00112e30(o->cape);
            }
            D_0069DE28[i].h = o->h4;
            D_003F8060[i] = i == 0 ? -18900 : -12650;
            if (kind == 2) {
                Sub *s;

                o->f6c = 0;
                s = o->vt->f((char *)o + o->vt->d);
                if (s->vt->f((char *)s + s->vt->d) & 1)
                    o->b10 >>= 1;
            }
            if (kind == 3) {
                D_0069DE50[i] = FUN_0017d9b0(o->f77c, 0);
                D_003F8040[i] = lump_get_entry(*o->f260, D_003D3920, 1);
                D_003F8048[i] = lump_get_entry(*o->f260, D_003D3930, 1);
            } else if (kind == 6) {
                D_0069DE50[i] = FUN_0017d9b0(o->f77c, 1);
                D_003F8040[i] = lump_get_entry(*o->f260, D_003D3940, 1);
                D_003F8048[i] = lump_get_entry(*o->f260, D_003D3950, 1);
            } else {
                if (kind == 11)
                    D_0069DE50[i] = FUN_0017d9b0(o->f77c, 4);
                else
                    D_0069DE50[i] = FUN_0017d9b0(o->f77c, 0);
            }
            FUN_00106570(&D_0069DDC0[i]);
            D_003F8038[i] = lump_get_entry(*o->f260, D_003D3960, 1);
            if (D_003F8038[i]) {
                FUN_00106a88(0.1f, &D_0069DDC0[i], D_003F8038[i], 0x1001);
                FUN_00106ca8(&D_0069DDC0[i]);
            }
            D_006C2D60[i].b68 = 0;
        }
        D_003F8058 = D_003FABF0 == 1;
        FUN_001a5f60();
        mzero(&m);
        v3_set(&t, 0.0f, 0.0f, 0.0f);
        FUN_00140fb0(&m);
        FUN_00141bf0(&m, 0, 0x4000);
        FUN_00141bf0(&m, 2, 0);
        world_set_view(&t, &m);
        FUN_001b36c0();
        FUN_0032ff88(0);
        D_003F8050 = 0;
        D_003F8055 = 0;
    } else if (D_003F8054 != 0) {
        if (D_003F8054 > 0 && ready())
            D_003F8054++;
        if (D_003F8054 >= 4 || D_003F8054 == -1) {
            D_003F78BF = 0;
            D_003F8534 = 1;
            D_003F7D90 = 1;
            D_003F7870 = 0;
            FUN_00172d10();
            FUN_00117160(10, 0);
            FUN_00330328();
            for (j = 0; j < 2; j++) {
                Obj *o = D_006C2D60[j].obj;

                o->h4 = D_0069DE28[j].h;
                if (o->cape) {
                    o->cape->v390 = D_0069DE28[j].v;
                    FUN_00113170(o->cape, D_0069DE28[j].f);
                    FUN_00112e30(o->cape);
                }
            }
            D_003F8064 = 0;
            D_003FA0FC = 0;
            texture_buffer_realloc();
            D_003F8054 = 0;
            D_003F8050 = 0;
            FUN_001a5f88();
            return 0;
        }
        return 1;
    }
end:
    FUN_001a6770();
    return 1;
}
