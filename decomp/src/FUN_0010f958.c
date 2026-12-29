#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

typedef struct Ang2 { s16 a[2]; } Ang2;
typedef struct Mixer { char p[0x28]; } Mixer;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct Model Model;
typedef struct Cape Cape;

extern void *D_003FA934;
extern s32 D_003F8058;
extern Ang2 D_003F6E20[];
extern s32 D_003FABF0;
extern s32 D_003FA948;
extern s32 D_003FA1A8;
#ifdef __mips__
extern struct { s32 v[2]; } D_003FA940S __asm__("D_003FA940");
#define D_003FA940 D_003FA940S.v
#else
extern s32 D_003FA940[2];
#endif
asm(".extern D_003F6E10, 4");
extern s32 D_003F6E10;
extern struct { u16 rg; u8 b; } D_003FB1C4;
extern u8 D_003FB1C6;
extern Mixer D_004BFD80[][4];
extern u64 D_004BFFC0[][4];
extern s32 D_004C0000[][4];
extern s16 D_004C0020[][4];
extern s16 D_004C0030[][4];
extern Model *D_004C0060[][4];
extern void *D_004C0080[][4];
extern void *D_004C00A0[][4];
extern void *D_004C00C0[][4];
extern Cape *D_004C00E0[][4];
extern s32 D_004C0100[][4];

extern void FUN_00172c30(V3 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00106c80(Mixer *, V3 *, s32, s32);
#ifdef __mips__
extern void FUN_00143570(Mat34 *, V3 *, s32, s32, s32, f32);
extern s32 gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s64, s32, s32);
extern void FUN_0017e048(void *, V3 *, s32, void *, s32, Mat34 *, f32);
#else
extern void FUN_00143570(Mat34 *, V3 *, s16, s16, s16, f32);
extern void gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s32, s32, s32);
extern void FUN_0017e048(void *, V3 *, s16, void *, f32, s32, Mat34 *);
#define FUN_0017e048(self, v, angle, h, idx, out, scale) FUN_0017e048(self, v, angle, h, scale, idx, out)
#endif
extern void FUN_001a6818(void *, u32, Mat34 *, f32);
extern void FUN_00142318(Mat34 *, f32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00141618(Mat34 *, Mat34 *, Mat34 *);
extern void FUN_001c8d90(Cape *, Model *, Mixer *, void *, V3 *, s16, s32, f32);
extern void FUN_00112d58(Cape *, Mat34 *);
extern void FUN_00112f30(Cape *, V3 *, s32);

static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }
static inline V3 *at(V3 *p, s32 i) { return &p[i]; }
static inline V3 *at2(V3 *p, s32 i) { return (V3 *)((char *)p + i * 12); }
static inline void mat_init(Mat34 *m) { lib_memset(m, 0, 0x30); }
static inline u64 tx(s32 i, s32 j) { return D_004BFFC0[i][j]; }
static inline s32 absi(s32 x) { return x < 0 ? -x : x; }

/* copia por valor: o chamador monta o vetor num temporario */
static inline V3 *cp(V3 *t, V3 *a, s32 i) { *t = a[i]; return t; }
#define CP(v) ({ f.a.t = *(V3 *)(i * 12 + (__SIZE_TYPE__)pos); &f.a.t; })
/* os dois ramos dividem a mesma regiao da pilha (CODEGEN_MAP C34) */
union Tmp {
    struct { V3 t; s32 p; Mat34 n; } a;
    struct { Mat34 n; s32 p[4]; V3 zero; s32 p2; } c;
};

static inline s32 get(s32 i) { return D_003FA940[i]; }
static inline s32 front(s32 i) { return D_003FA940[i] - (D_003FA940[i] == D_003F6E10 >> 1); }

#ifndef HERO_X /* o port leva os personagens para os lados da imagem larga */
#define HERO_X(x) (x)
#endif

void character_select_draw(void)
{
    struct { V3 light; s32 p; V3 pos[2]; s32 p2[2]; Ang2 ang; } fr;
#define light fr.light
#define pos fr.pos
#define ang fr.ang
    s32 last;
    s32 i, j;

    if (!D_003FA934 || !D_003F8058)
        return;
    v3_set(&light, 0.5f, -0.5f, 0.5f);
    FUN_00172c30(&light, 80, 80, 80, 0, 28, 28, 28, 4, 128);
    v3_set(&pos[0], HERO_X(-85.0f), 206.0f, -53.0f);
    v3_set(&pos[1], HERO_X(86.0f), 206.0f, -53.0f);
    pos[0].x -= 2.5f;
    pos[1].x += 2.5f;
    pos[0].z += 2.5f;
    pos[1].z += 2.5f;
    ang = D_003F6E20[0];
    if (D_003FABF0 < 2) {
        s32 one = 1;

        last = *imin(&one, &D_003FA948);
    } else
        last = 1;
    if (D_003FA1A8) {
        pos[0].x -= 10.0f;
        pos[1].x += 10.0f;
        pos[0].y += 7.5f;
        pos[1].y += 7.5f;
    }
    for (i = 0; i <= last; i++) {
        for (j = D_003FA940[i] - (D_003FA940[i] == D_003F6E10 >> 1); j >= 0; j--) {
            if (D_004C0060[i][j]) {
                Mat34 m;
                union Tmp f;
                s32 yaw;
                Cape *cape;

                mat_init(&m);
                yaw = D_004C0020[i][j];
                FUN_00106c80(&D_004BFD80[i][j], at2(pos, i), 0, 0);
                FUN_00143570(&m, CP(pos[i]), yaw, 0, 0, 1.499993f);
                gs_send_registers(D_004C0060[i][j], D_004C0080[i][j], 6, CP(pos[i]), &m, &D_004BFD80[i][j], D_004BFFC0[i][j], 0, 0);
                if (D_004C00A0[i][j]) {
                    mat_init(&f.a.n);
                    if (D_004C0000[i][j] == 3) {
                        FUN_0017e048(D_004C0060[i][j], CP(pos[i]), yaw, &D_004BFD80[i][j], 17, &f.a.n, 1.499993f);
                        FUN_001a6818(D_004C00A0[i][j], D_003FB1C4.rg | (D_003FB1C6 << 16) | 0x4000000, &f.a.n, 1.499993f);
                    } else
                        FUN_0017e048(D_004C0060[i][j], CP(pos[i]), yaw, &D_004BFD80[i][j], 0, &f.a.n, 1.499993f);
                    FUN_00142318(&f.a.n, 1.499993f);
                    gs_send_registers(D_004C00A0[i][j], D_004C00C0[i][j], 6, CP(pos[i]), &f.a.n, 0, -1, 0, 0);
                }
                cape = D_004C00E0[i][j];
                if (cape) {
                    mat_init(&f.c.n);
                    f.c.zero.x = 0.0f;
                    f.c.zero.y = 0.0f;
                    f.c.zero.z = 0.0f;
                    FUN_00140fb0(&f.c.n);
                    FUN_0017e048(D_004C0060[i][j], &f.c.zero, -0x4000, &D_004BFD80[i][j], 14, &f.c.n, 1.0f);
                    FUN_00141618(&f.c.n, &f.c.n, &m);
                    FUN_001c8d90(cape, D_004C0060[i][j], &D_004BFD80[i][j], 0, at(pos, i), yaw, 1, 1.499993f);
                    FUN_00112d58(cape, &f.c.n);
                    if (D_004C0100[i][j])
                        FUN_00112f30(cape, at(pos, i), 6);
                    else
                        D_004C0100[i][j] = 1;
                }
                if (D_003F6E10 >= 8) {
                    if (i == 0)
                        pos[0].x += 4.0f;
                    else
                        pos[i].x -= 4.0f;
                    pos[i].y += 36.5f;
                    pos[i].z += 4.0f;
                } else {
                    if (i == 0)
                        pos[0].x += 8.0f;
                    else
                        pos[i].x -= 8.0f;
                    pos[i].y += 32.0f;
                    pos[i].z += 8.0f;
                }
                if (D_004C0030[i][j]) {
                    if (absi(ang.a[i] - D_004C0020[i][j]) < absi(D_004C0030[i][j])) {
                        D_004C0020[i][j] = ang.a[i];
                        D_004C0030[i][j] = 0;
                    } else
                        D_004C0020[i][j] += D_004C0030[i][j];
                }
            }
        }
    }
}
