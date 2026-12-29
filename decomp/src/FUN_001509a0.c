#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
#include "../include/ee_abi.h"
asm(".extern D_003FAB68, 4");
asm(".extern D_003FAB6C, 4");
asm(".extern D_003FAB70, 4");
asm(".extern D_003FAB74, 4");
struct Mtx__FUN_00109f40 { f32 m[3][4]; };
typedef struct { f32 x, y, z; } Vec3__FUN_0018b7e0;
#define V3 Vec3__FUN_0018b7e0
struct S1D { s16 h[13]; };
struct V3__FUN_001427d0 { float x, y, z; };
typedef struct V3__FUN_001427d0 V3__FUN_001427d0;
struct P__FUN_00158368 { float x, y, z; };
struct P__FUN_00162bf8 { float x, y; };
typedef struct { s32 group; u16 unk4; u16 pad6; s32 count; s32 unkC; s32 cost; s32 pad14[3]; f32 gravity; } Emitter__FUN_0018b7e0;
struct V3__FUN_001a5a38 { float x, y, z; };
extern unsigned int D_003F727C;
void FUN_00140fb0(struct Mtx__FUN_00109f40 *);
void FUN_00141bf0(struct Mtx__FUN_00109f40 *, s32, s16);
float *FUN_001427d0(V3 *, struct Mtx__FUN_00109f40 *, V3 *);
float FUN_00142c98(short a0);
f32 FUN_00142d50(int a0);
short FUN_00142d70(float a0, float a1);
char *FUN_00158368(struct P__FUN_00158368 *a0);
int FUN_00162bf8(struct P__FUN_00162bf8 *a0);
void *lump_get_entry(char *a0, char *a1, int a2);
void *FUN_0017b380(int a0);
Emitter__FUN_0018b7e0 *FUN_0018b780(Emitter__FUN_0018b7e0 *, int, int, int, int, int, int, int, float, float, float, int, int, int, int, int);
void particle_add(Emitter__FUN_0018b7e0 *a0, Vec3__FUN_0018b7e0 *a1, Vec3__FUN_0018b7e0 *a2, f32 a3);
s32 FUN_001a4640(void *, V3 *, float);
#ifdef __mips__ /* a ordem antiga é a que dá o escalonamento original; os registradores são os mesmos */
void *LightEffect_construct(void *, V3 *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, f32, f32, f32);
#else
void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
void *Fire_construct(void *, V3 *);                           /* extern */
void FUN_00155c80(BYREF(V3), f32, Emitter__FUN_0018b7e0 *, Emitter__FUN_0018b7e0 *, Emitter__FUN_0018b7e0 *, s32);
void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern s32 D_003FAA5C;
s32 FUN_00191298(struct S1D *, V3 *, V3 *, s16);
f32 sqrtf(f32);
f32 fabsf(f32);             /* extern */
void *lib_memset(void *, s32, s32);                        /* extern */
s32 lib_sprintf(char *, char *, s32);                     /* extern */
extern char D_003CBD50[];
extern u32 D_003F7278;
extern s32 D_003F7360;
extern char D_003F7470[];
extern s32 D_003FAB68;
extern s32 D_003FAB6C;
extern s32 D_003FAB70;
extern s32 D_003FAB74;
extern Emitter__FUN_0018b7e0 D_00572880;
extern Emitter__FUN_0018b7e0 D_005728D8;
extern Emitter__FUN_0018b7e0 D_00572930;
extern Emitter__FUN_0018b7e0 D_00572988;
extern Emitter__FUN_0018b7e0 D_00572A90;
extern Emitter__FUN_0018b7e0 D_00572AE8;
extern Emitter__FUN_0018b7e0 D_00572B98;
extern Emitter__FUN_0018b7e0 D_00572BF0;
extern Emitter__FUN_0018b7e0 D_00572C48;
extern Emitter__FUN_0018b7e0 D_00572CA0;
extern Emitter__FUN_0018b7e0 D_00572CF8;
extern Emitter__FUN_0018b7e0 D_00572D50;
extern Emitter__FUN_0018b7e0 D_00572DA8;
extern Emitter__FUN_0018b7e0 D_00572E00;
extern Emitter__FUN_0018b7e0 D_00572E58;
extern Emitter__FUN_0018b7e0 D_00572EB0;
extern Emitter__FUN_0018b7e0 D_00572F08;
extern Emitter__FUN_0018b7e0 D_00572F60;
extern Emitter__FUN_0018b7e0 D_00572FB8;
extern Emitter__FUN_0018b7e0 D_00573010;
extern Emitter__FUN_0018b7e0 D_00573068;
extern Emitter__FUN_0018b7e0 D_005730C0;
extern Emitter__FUN_0018b7e0 D_00573118;
extern Emitter__FUN_0018b7e0 D_00573170;
extern Emitter__FUN_0018b7e0 D_005731C8;
extern Emitter__FUN_0018b7e0 D_00573220;
extern Emitter__FUN_0018b7e0 D_00573278;
extern Emitter__FUN_0018b7e0 D_005732D0;
extern Emitter__FUN_0018b7e0 D_00573328;
extern Emitter__FUN_0018b7e0 D_00573380;
extern Emitter__FUN_0018b7e0 D_005733D8;
extern Emitter__FUN_0018b7e0 D_00573430;
extern Emitter__FUN_0018b7e0 D_00573488;
extern Emitter__FUN_0018b7e0 D_005734E0;

/* So para o casamento no GCC 2.95 (nenhum gera codigo). Todos no case 0x9:
 * - MATCH_DELAY_SET(q, n): da a `q = &vD0` uma dependencia de saida, para o addiu sair depois dos swc1;
 * - MATCH_DELAY(n): 1 ciclo a mais no mul seguinte, para o addiu sair antes dele;
 * - MATCH_Q_A0(q): faz `q` viver em outro bloco e conflitar com v0/v1, para ficar em a0. */
#ifdef __mips__
#define MATCH_DELAY_SET(q, n) __asm__("" : "=r"(q), "=f"(n) : "1"(n))
#define MATCH_DELAY(n) __asm__("" : "=f"(n) : "0"(n))
#define MATCH_Q_A0(q) { s32 u; s32 v; __asm__("" : "=r"(q), "=r"(u), "=r"(v)); __asm__("" : : "r"(q), "r"(u), "r"(v)); }
/* No jogo a struct de 26 bytes ocupa os slots de v60 e v70 (sp+0x60..0x79); com union, 3 blocos mudam de alocacao. */
#define S1D_LOCAL
#define S1D_PTR ((struct S1D *) &v60)
#else
#define MATCH_DELAY_SET(q, n)
#define MATCH_DELAY(n)
#define MATCH_Q_A0(q)
#define S1D_LOCAL struct S1D s1d;
#define S1D_PTR (&s1d)
#endif

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline u32 rnd2(void) {
    D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
    return D_003F727C >> 16;
}
static inline f32 rndf(void) {
    return (f32) (s32) rnd() * 0.000015258789f;
}
static inline void vset(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void vset2(V3 *v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}
static inline void mtx_clear(struct Mtx__FUN_00109f40 *m) {
    lib_memset(m, 0, sizeof(*m));
}
static inline void s1d_init(struct S1D *o, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f, s16 g, s16 h, s16 i, s16 j, s16 k, s16 l, s16 m) {
    o->h[0] = a;
    o->h[1] = b;
    o->h[2] = c;
    o->h[3] = d;
    o->h[4] = e;
    o->h[5] = f;
    o->h[6] = g;
    o->h[7] = h;
    o->h[8] = i;
    o->h[9] = j;
    o->h[10] = k;
    o->h[11] = l;
    o->h[12] = m;
}
static inline f32 vdot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}
static inline void vrand(V3 *v) {
    do {
        v->x = 2.0f * rndf() - 1.0f;
        v->y = 2.0f * rndf() - 1.0f;
        v->z = 2.0f * rndf() - 1.0f;
    } while (vdot(v, v) > 1.0f);
}
static inline void vscale(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}
static inline V3 *vmul(V3 *o, V3 *a, f32 k) {
    o->x = a->x * k;
    o->y = a->y * k;
    o->z = a->z * k;
    return o;
}
static inline void vadd(V3 *a, V3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void FUN_001509a0(u32 arg0, V3 *arg1, V3 *arg2) {
    V3 v30;
    V3 v40;
    V3 v50;
    V3 v60;
    V3 v70;
    V3 v80;
    union {
        V3 v;
        char buf[64];
        struct { f32 p[4]; V3 v; } a;
        struct { f32 p[4]; struct Mtx__FUN_00109f40 m; } m;
    } u2;
    V3 vD0;
    V3 vE0;
    S1D_LOCAL
    V3 *dir = &v40;
    V3 *dir2 = dir;
    V3 *pos = &v30;
    V3 *pos2 = pos;
    s32 r;

    v30 = *arg1;
    v40 = *arg2;
    if ((arg0 == 5) || (FUN_00162bf8((struct P__FUN_00162bf8 *) pos) != 0)) {
        v50.x = 0.0f;
        v50.y = 0.0f;
        v50.z = 0.0f;
        switch (arg0) {
            case 0x0:
            case 0x64:
            break;
            case 0x1:
            if (D_003F7360 == 0) {
                break;
            }
            case 0x9:
            {
                s32 i;
                V3 *q;
                r = rnd() % 12U;
                v50.x = pos->x - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.y = pos->y - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.z = pos->z - 6.0f + (f32) r;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                vset(&v80, 0.0f, 0.0f, 0.0f);
                vrand(&v80);
                v60.z = 0.0f;
                vscale(&v80, 1.0f / sqrtf(vdot(&v80, &v80)));
                vscale(&v80, 34.0f);
                v80.z += 4.0f;
                lib_sprintf(u2.buf, D_003CBD50, (rnd() & 3) + 1);
                FUN_001a4640(lump_get_entry(D_003F7470, u2.buf, 1), pos, 1.0f);
                for (i = 0; i < 300; i++) {
                    f32 t;
                    vset(&vD0, 0.0f, 0.0f, 0.0f);
                    vrand(&v60);
                    {
                        f32 x;
                        f32 y;
                        f32 z;
                        f32 n;
                        s32 s;
                        x = v60.x * 7.86f;
                        y = v60.y * 7.86f;
                        z = v60.z * 7.86f;
                        v60.y = y;
                        v60.z = z;
                        s = rnd();
                        n = (f32) s;
                        MATCH_DELAY_SET(q, n);
                        MATCH_DELAY(n);
                        t = n * 0.000015258789f;
                        q = &vD0;
                        vmul(&vD0, &v80, t);
                        v60.x = x + vD0.x;
                        v60.y += q->y;
                        v60.z += q->z;
                    }
                    vrand(&v70);
                    v70.x = v50.x;
                    v70.y = v50.y;
                    v70.z = v50.z;
                    if (arg0 == 1) {
                        particle_add(&D_00572A90, &v70, &v60, 0.0f);
                    } else {
                        particle_add(&D_00572AE8, &v70, &v60, 0.0f);
                    }
                }
                MATCH_Q_A0(q);
                break;
            }
            case 0x2:
            {
                r = rnd() % 24U;
                v50.x = pos->x - 12.0f + (f32) r;
                r = rnd() % 24U;
                v50.y = pos->y - 12.0f + (f32) r;
                r = rnd() % 36U;
                v50.z = pos->z - 18.0f + (f32) r;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 150; i++) {
                        vrand(&v60);
                        vscale(&v60, 10.45f);
                        v70.x = (f32) ((s32) (rnd() % 12U) - 6) + v50.x;
                        v70.y = (f32) ((s32) (rnd() % 12U) - 6) + v50.y;
                        v70.z = (f32) ((s32) (rnd() % 12U) - 6) + v50.z;
                        particle_add((Emitter__FUN_0018b7e0 *) FUN_00158368((struct P__FUN_00158368 *) &v70), &v70, &v60, 0.0f);
                    }
                }
                break;
            }
            case 0x3:
            case 0x6:
            {
                r = rnd() % 12U;
                v50.x = pos->x - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.y = pos->y - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.z = pos->z - 6.0f + (f32) r + 18.0f;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 150; i++) {
                        vrand(&v60);
                        if (arg0 == 6) {
                            vscale(&v60, 16.0f);
                        } else {
                            vscale(&v60, 10.16f);
                        }
                        v70.x = v50.x;
                        v70.y = v50.y;
                        v70.z = v50.z;
                        particle_add(&D_00572B98, &v70, &v60, 0.0f);
                    }
                }
                break;
            }
            case 0x4:
            {
                r = rnd() % 12U;
                v50.x = pos->x - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.y = pos->y - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.z = pos->z - 6.0f + (f32) r + 18.0f;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 150; i++) {
                        vrand(&v60);
                        vscale(&v60, 16.0f);
                        v70.x = (f32) ((s32) (rnd() % 24U) - 12) + v50.x;
                        v70.y = (f32) ((s32) (rnd() % 24U) - 12) + v50.y;
                        v70.z = (f32) ((s32) (rnd() % 24U) - 12) + v50.z;
                        particle_add(&D_00572BF0, &v70, &v60, 0.0f);
                    }
                }
                break;
            }
            case 0x5:
            {
                {
                    s32 n = (rnd2() & 1) + 3;
                    s32 i;
                    for (i = 0; i < n; i++) {
                        r = rnd2() % 12U;
                        v50.x = pos->x - 6.0f + (f32) r;
                        r = rnd2() % 12U;
                        v50.y = pos->y - 6.0f + (f32) r;
                        r = rnd2() % 18U;
                        v50.z = pos->z + (f32) r;
                        Fire_construct(FUN_0017b380(0x60), &v50);
                    }
                }
                break;
            }
            case 0x7:
            {
                {
                    s32 i;
                    for (i = 0; i < 3; i++) {
                        vset(&v60, 0.0f, 0.0f, 0.0f);
                        vrand(&v50);
                        vscale(&v50, 15.75f);
                        v50.z = v50.z * 0.75f + 0.07f;
                        vrand(&v60);
                        vscale(&v60, 4.75f);
                        v60.x += 0.0f;
                        v60.z = v60.z * 0.77f + 6.05f;
                        v50.x += pos->x;
                        v50.y += pos->y;
                        v50.z += pos->z;
                        particle_add(&D_00572C48, &v50, &v60, 0.0f);
                    }
                }
                break;
            }
            case 0x14:
            {
                {
                    s32 i;
                    for (i = 0; i < 3; i++) {
                        vset(&v60, 0.0f, 0.0f, 0.0f);
                        vrand(&v50);
                        vscale(&v50, 15.75f);
                        v50.z = v50.z * 0.75f + 0.07f;
                        vrand(&v60);
                        vscale(&v60, 4.75f);
                        v60.x += 0.0f;
                        v60.z = v60.z * 0.77f + 6.05f;
                        v50.x += pos->x;
                        v50.y += pos->y;
                        v50.z += pos->z;
                        particle_add(&D_00572CA0, &v50, &v60, 0.0f);
                    }
                }
                break;
            }
            case 0x8:
            {
                r = rnd() % 24U;
                v50.x = pos->x - 12.0f + (f32) r;
                r = rnd() % 24U;
                v50.y = pos->y - 12.0f + (f32) r;
                r = rnd() % 36U;
                v50.z = pos->z - 18.0f + (f32) r;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 300; i++) {
                        vrand(&v60);
                        vscale(&v60, 10.45f);
                        v70.x = (f32) ((s32) (rnd() % 24U) - 12) + v50.x;
                        v70.y = (f32) ((s32) (rnd() % 24U) - 12) + v50.y;
                        v70.z = (f32) ((s32) (rnd() % 24U) - 12) + v50.z;
                        particle_add(&D_00572CF8, &v70, &v60, 0.0f);
                    }
                }
                break;
            }
            case 0xA:
            {
                r = rnd() % 10U;
                v50.x = pos->x - 5.0f + (f32) r;
                r = rnd() % 10U;
                v50.y = pos->y - 5.0f + (f32) r;
                r = rnd() % 10U;
                v50.z = pos->z - 5.0f + (f32) r;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 25; i++) {
                        vrand(&v60);
                        vscale(&v60, 5.45f);
                        v70.x = (f32) ((s32) (rnd() % 24U) - 12) + v50.x;
                        v70.y = (f32) ((s32) (rnd() % 24U) - 12) + v50.y;
                        v70.z = (f32) ((s32) (rnd() % 24U) - 12) + v50.z;
                        particle_add(&D_00572D50, &v70, &v60, 0.0f);
                    }
                }
                r = rnd() % 12U;
                v50.x = pos->x - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.y = pos->y - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.z = pos->z - 6.0f + (f32) r + 18.0f;
                {
                    s32 i;
                    for (i = 0; i < 80; i++) {
                        vrand(&v60);
                        vscale(&v60, 20.0f);
                        v70.x = (f32) ((s32) (rnd() % 24U) - 12) + v50.x;
                        v70.y = (f32) ((s32) (rnd() % 24U) - 12) + v50.y;
                        v70.z = (f32) ((s32) (rnd() % 24U) - 12) + v50.z;
                        particle_add(&D_00572DA8, &v70, &v60, 0.0f);
                    }
                }
                break;
            }
            case 0xB:
            case 0xC:
            {
                r = rnd() % 10U;
                v50.x = pos->x - 5.0f + (f32) r;
                r = rnd() % 10U;
                v50.y = pos->y - 5.0f + (f32) r;
                r = rnd() % 10U;
                v50.z = pos->z - 5.0f + (f32) r;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 15; i++) {
                        vrand(&v60);
                        vscale(&v60, 5.45f);
                        v70.x = (f32) ((s32) (rnd() % 24U) - 12) + v50.x;
                        v70.y = (f32) ((s32) (rnd() % 24U) - 12) + v50.y;
                        v70.z = (f32) ((s32) (rnd() % 24U) - 12) + v50.z;
                        particle_add(&D_00572E00, &v70, &v60, 0.0f);
                    }
                }
                r = rnd() % 12U;
                v50.x = pos->x - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.y = pos->y - 6.0f + (f32) r;
                r = rnd() % 12U;
                v50.z = pos->z - 6.0f + (f32) r + 18.0f;
                {
                    s32 i;
                    for (i = 0; i < 20; i++) {
                        vrand(&v60);
                        vscale(&v60, 40.0f);
                        v70.x = (f32) ((s32) (rnd() % 24U) - 12) + v50.x;
                        v70.y = (f32) ((s32) (rnd() % 24U) - 12) + v50.y;
                        v70.z = (f32) ((s32) (rnd() % 24U) - 12) + v50.z;
                        particle_add(&D_00572E58, &v70, &v60, 0.0f);
                    }
                }
                if (arg0 == 0xB) {
                    {
                        s32 i;
                        for (i = 0; i < 5; i++) {
                            vset(&u2.v, 0.0f, 0.0f, 0.0f);
                            vrand(&u2.v);
                            v80 = u2.v;
                            v80.x = v80.x * 5.0f + v50.x;
                            v80.y = v80.y * 5.0f + v50.y;
                            v80.z = v80.z * 5.0f + v50.z;
                            vset(&u2.a.v, 0.0f, 0.0f, 0.0f);
                            vrand(&u2.a.v);
                            u2.v = u2.a.v;
                            vscale(&u2.v, 21.6f);
                            u2.v.z += 1.633f;
                            particle_add(&D_00572EB0, &v80, &u2.v, 0.0f);
                        }
                    }
                }
                break;
            }
            case 0xD:
            case 0xE:
            case 0xF:
            {
                s16 ang;
                f32 rad;
                v50 = *pos2;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                ang = rnd();
                rad = rndf();
                v50.x += FUN_00142c98(ang) * rad * 15.0f;
                v50.y += FUN_00142d50(ang) * rad * 15.0f;
                v50.z += (rndf() + -0.5f) * 15.0f;
                if (arg0 == 0xD) {
                    particle_add(&D_00572F08, &v50, &v60, 0.0f);
                }
                if (arg0 == 0xE) {
                    particle_add(&D_00572F60, &v50, &v60, 0.0f);
                }
                if (arg0 == 0xF) {
                    particle_add(&D_00572FB8, &v50, &v60, 0.0f);
                }
                break;
            }
            case 0x10:
            {
                s16 ang;
                f32 rad;
                v50 = *pos2;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                ang = rnd();
                rad = rndf();
                v50.x += FUN_00142c98(ang) * rad * 15.0f;
                v50.y += FUN_00142d50(ang) * rad * 15.0f;
                v50.z += (rndf() + -0.5f) * 15.0f;
                particle_add(&D_00573010, &v50, &v60, 0.0f);
                break;
            }
            case 0x12:
            {
                s16 ang;
                f32 rad;
                v50 = *pos2;
                vset(&v60, 0.0f, 0.0f, 0.0f);
                ang = rnd();
                rad = rndf();
                v50.x += FUN_00142c98(ang) * rad * 15.0f;
                v50.y += FUN_00142d50(ang) * rad * 15.0f;
                v50.z += (rndf() + -0.5f) * 15.0f;
                particle_add(&D_00573068, &v50, &v60, 0.0f);
                break;
            }
            case 0x11:
            {
                vset(&v60, 0.0f, 0.0f, 0.0f);
                particle_add(&D_005730C0, pos, &v60, 0.0f);
                break;
            }
            case 0x13:
            {
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vrand(&v60);
                vscale(&v60, 21.6f);
                v60.z += 1.633f;
                particle_add(&D_00573118, pos, &v60, 0.0f);
                if (rnd() % 10U == 0) {
                    vscale(&v60, 0.25f);
                    particle_add(&D_00573170, pos, &v60, 0.0f);
                }
                break;
            }
            case 0x15:
            {
                {
                    s32 i;
                    V3 *p50;
                    for (i = 0; i < 5; i++) {
                        v50 = *pos2;
                        vset(&v70, 0.0f, 0.0f, 0.0f);
                        vrand(&v70);
                        v60 = v70;
                        v60.z = fabsf(v60.z);
                        vscale(&v60, 36.0f);
                        v50.x += v60.x;
                        v50.y += v60.y;
                        v50.z += v60.z;
                        vset(&v80, 0.0f, 0.0f, 0.0f);
                        vrand(&v80);
                        p50 = &v50;
                        v70 = v80;
                        v70.z = fabsf(v70.z);
                        vscale(&v70, 12.0f);
                        particle_add(&D_005731C8, p50, &v70, 0.0f);
                    }
                }
                {
                    s32 i;
                    V3 *p50;
                    for (i = 0; i < 5; i++) {
                        v50 = *pos2;
                        vset(&v70, 0.0f, 0.0f, 0.0f);
                        vrand(&v70);
                        v60 = v70;
                        v60.z = fabsf(v60.z);
                        vscale(&v60, 6.0f);
                        v50.x += v60.x;
                        v50.y += v60.y;
                        v50.z += v60.z;
                        vset(&v80, 0.0f, 0.0f, 0.0f);
                        vrand(&v80);
                        p50 = &v50;
                        v70 = v80;
                        v70.z = fabsf(v70.z) * 0.5f;
                        vscale(&v70, 24.0f);
                        particle_add(&D_00573220, p50, &v70, 0.0f);
                    }
                }
                break;
            }
            case 0x16:
            {
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vrand(&v60);
                if (v60.z < 0.0f) {
                    v60.z = -v60.z;
                }
                vscale(&v60, 5.0f);
                v60.z *= 5.0f;
                particle_add(&D_00573278, pos, &v60, 0.0f);
                vrand(&v60);
                if (v60.z < 0.0f) {
                    v60.z = -v60.z;
                }
                vscale(&v60, 1.28f);
                v60.z *= 24.72f;
                particle_add(&D_005732D0, pos, &v60, 0.0f);
                break;
            }
            case 0x17:
            face_sprite_add(BYREF_ARG(*pos), 1000.0f, 7000.0f, 0x92, 0x46, 0xC9, 0xFF, D_003FAA5C, 0, 2);
#ifdef __mips__
            LightEffect_construct(FUN_0017b380(0xC8), pos, 146.0f, 70.0f, 201.0f, -16.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 72.0f, 12.0f, 1.0f, 0.5f);
#else
            LightEffect_construct(FUN_0017b380(0xC8), pos, 0, 0, 146.0f, 70.0f, 201.0f, -16.0f, 0.0f, 0.0f, 0.0f, 0.0f, 72.0f, 12.0f, 1.0f, 0.5f);
#endif
            break;
            case 0x18:
            {
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 10; i++) {
                        vset(&u2.v, 0.0f, 0.0f, 0.0f);
                        vrand(&u2.v);
                        v80 = u2.v;
                        vscale(&v80, 3.0f);
                        vset(&u2.v, pos->x + v80.x, pos->y + v80.y, pos->z + v80.z);
                        v60 = u2.v;
                        particle_add(&D_00573328, &v60, &v70, 0.0f);
                    }
                }
                break;
            }
            case 0x19:
            {
                vset(&v60, 0.0f, 0.0f, 0.0f);
                vset(&v70, 0.0f, 0.0f, 0.0f);
                {
                    s32 i;
                    for (i = 0; i < 100; i++) {
                        vset(&u2.v, 0.0f, 0.0f, 0.0f);
                        vrand(&u2.v);
                        v80 = u2.v;
                        vscale(&v80, 3.0f);
                        vset(&u2.v, pos->x + v80.x, pos->y + v80.y, pos->z + v80.z);
                        v60 = u2.v;
                        vrand(&v70);
                        vscale(&v70, 20.0f);
                        particle_add(&D_00573380, &v60, &v70, 0.0f);
                    }
                }
                {
                    s32 i;
                    for (i = 0; i < 100; i++) {
                        vset(&u2.v, 0.0f, 0.0f, 0.0f);
                        vrand(&u2.v);
                        v80 = u2.v;
                        vscale(&v80, 3.0f);
                        vset(&u2.v, pos->x + v80.x, pos->y + v80.y, pos->z + v80.z);
                        v60 = u2.v;
                        vrand(&v70);
                        vscale(&v70, 20.0f);
                        particle_add(&D_005733D8, &v60, &v70, 0.0f);
                    }
                }
                break;
            }
            case 0x1A:
            {
                v60 = *pos2;
                v70 = *dir2;
                vscale(&v70, 50.0f);
                {
                    s32 i;
                    for (i = 0; i < 1; i++) {
                        particle_add(&D_00573430, &v60, &v70, 0.0f);
                    }
                }
                break;
            }
            case 0x1B:
            FUN_00155c80(BYREF_ARG(*pos), 1.0f, 0, 0, 0, 0);
            break;
            case 0x20:
            FUN_00155c80(BYREF_ARG(*pos), 10.0f, 0, 0, 0, 0);
            break;
            case 0x1C:
            if (D_003FAB68 == 0) {
                FUN_0018b780(&D_00572880, 0, 0xF0, 0, 200, 160, 160, 160, 3.5f, 5.9f, -5.5f, 170, 2, 2, 2, 0);
                D_003FAB68 = 1;
            }
            if (D_003FAB6C == 0) {
                FUN_0018b780(&D_005728D8, 0, 0x80, 0, 128, 0, 16, 0, 58.0f, 37.0f, 0.0f, 32, 1, 1, 6, 0);
                D_003FAB6C = 1;
            }
            if (D_003FAB70 == 0) {
                FUN_0018b780(&D_00572930, 0x40, 0x40, 0x70, 257, 16, 16, 64, 66.0f, 140.0f, 0.0f, 0, 1, 1, 2, 0);
                D_003FAB70 = 1;
            }
            FUN_00155c80(BYREF_ARG(*pos), 5.0f, &D_00572880, &D_005728D8, &D_00572930, 0);
            break;
            case 0x1D:
            {
                s32 i;
                for (i = 0; i < 5; i++) {
                    s1d_init(S1D_PTR, 0, 0, 7, 1, 1, 40, 0, 0, 0, 0, 0, 20, 0);
                    vset(&v80, 0.0f, 0.0f, 0.0f);
                    vset(&u2.v, 0.0f, 0.0f, 0.0f);
                    FUN_00191298(S1D_PTR, &v80, &u2.v, 0x14);
                    if (dir->x != 0.0f || dir->y != 0.0f || dir->z != 0.0f) {
                        mtx_clear(&u2.m.m);
                        FUN_00140fb0(&u2.m.m);
                        FUN_00141bf0(&u2.m.m, 2, (s16) (FUN_00142d70(dir->y, dir->x) + 0x4000));
                        vset2(&vE0, dir->x, dir->y);
                        FUN_00141bf0(&u2.m.m, 0, FUN_00142d70(sqrtf(vE0.x * vE0.x + vE0.y * vE0.y), dir->z));
                        FUN_001427d0(&v80, &u2.m.m, &v80);
                        FUN_001427d0(&u2.v, &u2.m.m, &u2.v);
                    }
                    {
                        vset(&u2.a.v, pos->x + v80.x, pos->y + v80.y, pos->z + v80.z);
                        if (D_003FAB74 == 0) {
                            FUN_0018b780(&D_00572988, 0xFF, 0xC8, 0x30, 176, -10, -10, -10, 17.0f, 47.0f, 0.0f, 0, 2, 1, 1, 0);
                            D_003FAB74 = 1;
                        }
                        particle_add(&D_00572988, &u2.a.v, &u2.v, 0.0f);
                    }
                }
                break;
            }
            case 0x1E:
            {
                {
                    s32 i;
                    for (i = 0; i < 100; i++) {
                        vset(&v70, 0.0f, 0.0f, 0.0f);
                        vrand(&v70);
                        v60 = v70;
                        v80.x = v60.x * 15.0f;
                        v80.y = v60.y * 15.0f;
                        v80.z = v60.z * 15.0f;
                        vset(&v70, pos->x + v80.x, pos->y + v80.y, pos->z + v80.z);
                        v80.x = v60.x * 25.0f;
                        v80.y = v60.y * 25.0f;
                        v80.z = v60.z * 25.0f;
                        particle_add(&D_00573488, &v70, &v80, 0.0f);
                    }
                }
                break;
            }
            case 0x1F:
            {
                {
                    s32 i;
                    for (i = 0; i < 100; i++) {
                        vset(&v70, 0.0f, 0.0f, 0.0f);
                        vrand(&v70);
                        v60 = v70;
                        v80.x = v60.x * 15.0f;
                        v80.y = v60.y * 15.0f;
                        v80.z = v60.z * 15.0f;
                        vset(&v70, pos->x + v80.x, pos->y + v80.y, pos->z + v80.z);
                        v80.x = v60.x * 25.0f;
                        v80.y = v60.y * 25.0f;
                        v80.z = v60.z * 25.0f;
                        particle_add(&D_005734E0, &v70, &v80, 0.0f);
                    }
                }
                break;
            }
        }
    }
}
