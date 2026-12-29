/* FUN_001a6b40: desenha o retrato 3D do personagem escolhido (um por jogador, D_003F8064):
 * luz, matriz de camera, modelo principal, efeito por tipo (3 ou 6) e a capa. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct Info { char p[0x28]; } Info;

typedef struct Actor {
    char p0[4];
    u16 f4;             /* 0x4 */
    char p6[0x496];
    void *cloth;        /* 0x49C */
    char p4A0[0x2DC];
    void *model;        /* 0x77C */
    void *tex;          /* 0x780 */
} Actor;

typedef struct Player {
    s32 kind;           /* 0x0 */
    char p4[0x68];
    Actor *actor;       /* 0x6C */
    char p70[0x48];
} Player;

asm(".extern D_003F8058, 4");
asm(".extern D_003F8064, 4");
asm(".extern D_003F8038, 8");
asm(".extern D_003F8040, 8");
asm(".extern D_003F8048, 8");
asm(".extern D_003F8060, 4");
extern s32 D_003F8058;
extern s32 D_003F8064;
extern s32 D_003F8038[2];
extern void *D_003F8040[2];
extern void *D_003F8048[2];
extern s16 D_003F8060[2];
extern struct { u16 rg; u8 b; } D_003FB1C4;
extern u8 D_003FB1C6;
extern Info D_0069DDC0[];
extern V3 D_0069DE10[];
extern u64 D_0069DE50[];
extern Player D_006C2D60[];

extern void FUN_00172c30(BYREF(V3) dir, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 kind);
extern void *lib_memset(void *, s32, u32);
extern s32 FUN_0031c488(void);
extern void FUN_00106c80(void *, V3 *, s32, s32);
extern void FUN_00143570(Mat *, BYREF(V3), s16, s16, s16, f32);
#ifdef __mips__
extern void gs_send_registers(void *, void *, s32, V3, Mat *, void *, u64, s32, s32);
#else
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat *, void *, s32, s32, s32);
#endif
#ifdef __mips__
extern void FUN_0017e048(void *, V3, s16, void *, s32, Mat *, f32);
#else
/* no PC a ordem dos parâmetros é a da definição */
extern void FUN_0017e048(void *, BYREF(V3), s16, void *, f32, s32, Mat *);
#define FUN_0017e048(self, axis, angle, h, idx, out, scale) FUN_0017e048(self, BYREF_ARG(axis), angle, h, scale, idx, out)
#endif
extern void FUN_001a6818(void *, u32, Mat *, f32);
extern void FUN_00142318(Mat *, f32);
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);
extern void FUN_00140fb0(Mat *);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_001c8d90(void *, void *, void *, Actor *, V3 *, s16, s32, f32);
extern void FUN_00112d58(void *, Mat *);
extern void FUN_00112f30(void *, V3 *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void mat_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }

void FUN_001a6b40(void)
{
    V3 dir;
    Mat cam;
    V3 pos;
    Mat m;
    V3 zero;
    f32 scale;
    f32 x, z;
    s32 kind;
    Actor *actor;
    void *model;
    void *tex;

    if (D_003F8058 == 0 || D_003F8038[D_003F8064] == 0)
        return;
    v3_set(&dir, D_0069DE10[D_003F8064].x, D_0069DE10[D_003F8064].y, D_0069DE10[D_003F8064].z);
    FUN_00172c30(BYREF_ARG(dir), 0x50, 0x50, 0x50, 0, 0x10, 0x10, 0x10, 0, 0x80);
    scale = 1.75f;
    z = -65.0f;
    mat_zero(&cam);
    if (FUN_0031c488() >= 0x2D0)
        scale = 1.65f;
    if (D_003F8064 == 0)
        v3_set(&pos, 55.0f, 206.0f, z);
    else
        v3_set(&pos, -66.0f, 206.0f, z);
    if (FUN_0031c488() >= 0x2D0)
        pos.x += D_003F8064 == 0 ? 22.0f : -2.0f;
    FUN_00106c80(&D_0069DDC0[D_003F8064], &pos, 0, 0);
    FUN_00143570(&cam, BYREF_ARG(pos), D_003F8060[D_003F8064], 0, 0, scale);
    actor = D_006C2D60[D_003F8064].actor;
    kind = D_006C2D60[D_003F8064].kind;
    model = actor->model;
    tex = actor->tex;
    gs_send_registers(model, tex, 6, BYREF_ARG(pos), &cam, &D_0069DDC0[D_003F8064], D_0069DE50[D_003F8064], 0, 0);
    if (D_003F8040[D_003F8064] != 0) {
        mat_zero(&m);
        if (kind == 3) {
            FUN_0017e048(model, pos, D_003F8060[D_003F8064], &D_0069DDC0[D_003F8064], 0x11, &m, scale);
            FUN_001a6818(D_003F8040[D_003F8064], D_003FB1C4.rg | (D_003FB1C6 << 16) | 0x4000000, &m, scale);
        } else if (kind == 6) {
            FUN_0017e048(model, pos, D_003F8060[D_003F8064], &D_0069DDC0[D_003F8064], 0, &m, scale);
        }
        FUN_00142318(&m, scale);
        gs_send_registers(D_003F8040[D_003F8064], D_003F8048[D_003F8064], 6, BYREF_ARG(pos), &m, 0, -1, 0, 0);
    }
    FUN_0017ea50();
    FUN_00172898();
    if (actor->cloth != 0) {
        mat_zero(&m);
        v3_set(&zero, 0.0f, 0.0f, 0.0f);
        FUN_00140fb0(&m);
        *&actor->f4 = D_003F8060[D_003F8064];
        FUN_0017e048(model, zero, -0x4000, &D_0069DDC0[D_003F8064], 0xE, &m, 1.0f);
        FUN_00141618(&m, &m, &cam);
        FUN_001c8d90(actor->cloth, model, &D_0069DDC0[D_003F8064], actor, &pos, D_003F8060[D_003F8064], 1, 1.0f);
        FUN_00112d58(actor->cloth, &m);
        FUN_00112f30(actor->cloth, &pos, 6);
    }
}
