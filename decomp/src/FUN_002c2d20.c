/*
 * Molde das irmãs FUN_002c2d20 e FUN_002e6b20: se o objeto preso (0x488) existe,
 * monta a matriz a partir da posição e do ângulo, atualiza o modelo e recalcula
 * o volume (posição deslocada pelo ângulo, altura e raio).
 */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[4][3]; } Mat34;

/* entrada de vtable do g++ 2.95: ajuste do this + função */
struct VE { s16 d; s16 i; void *f; };

typedef struct Obj {
    char *vt;           /* 0x000 */
    s16 ang;            /* 0x004 */
    char p006[0xA];
    u8 f10;             /* 0x010 */
    char p011[0x477];
    void *f488;         /* 0x488 */
} Obj;

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })

typedef void *(*PFP)(void *);
typedef V3 *(*PFV3)(void *);
typedef f32 (*PFF)(void *);

extern void *FUN_00374bec(void *, s32, s32); /* memset */
extern void FUN_00143018(Mat34 *, V3, s32);
extern void FUN_0017e048(void *, V3 *, s32, void *, s32, Mat34 *, f32);
extern void *FUN_00141618(Mat34 *, Mat34 *, Mat34 *); /* devolve Mat34 por valor */
extern void FUN_00112d58(void *, Mat34 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00112ed8(void *, V3 *, f32, f32, s32);

static inline void mzero(Mat34 *m) { FUN_00374bec(m, 0, sizeof(Mat34)); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

void FUN_002c2d20(Obj *self)
{
    if (self->f488 != 0) {
        char pad[16];   /* local sem uso no original (quadro 16 bytes maior) */
        Mat34 m;
        Mat34 root;
        V3 pos;
        V3 zero;
        V3 v;
        V3 a;
        V3 b;
        void *mdl;
        V3 *px;
        V3 *py;
        f32 h;

        mzero(&m);
        mzero(&root);
        pos = *VCALL(PFV3, self, 0x8);
        v3_set(&zero, 0.0f, 0.0f, 0.0f);
        FUN_00143018(&m, pos, self->ang);
        mdl = VCALL(PFP, VCALL(PFP, self, 0x138), 0x10);
        FUN_0017e048(mdl,
                     &zero,
                     0,
                     VCALL(PFP, VCALL(PFP, VCALL(PFP, self, 0x120), 0x40), 0x58),
                     14,
                     &root,
                     1.0f);
        FUN_00141618(&root, &root, &m);
        FUN_00112d58(self->f488, &root);
        px = VCALL(PFV3, self, 0x8);
        py = VCALL(PFV3, self, 0x8);
        v3_set(&v, px->x, py->y, 3.0f);
        if (VCALL(PFF, self, 0x88) != 0.0f) {
            v.x += FUN_00142c98(self->ang) * VCALL(PFF, self, 0x88);
            v.y += FUN_00142d50(self->ang) * VCALL(PFF, self, 0x88);
        }
        a = v;
        h = VCALL(PFF, self, 0x38) * 0.5f;
        v3_set(&b, a.x, a.y, a.z + h);
        FUN_00112ed8(self->f488,
                     &b,
                     (f32)self->f10,
                     VCALL(PFF, VCALL(PFP, self, 0x138), 0x80),
                     3);
    }
}
