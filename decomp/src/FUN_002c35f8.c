/*
 * Molde das irmãs FUN_002c2498 e FUN_002e6350: monta a matriz e os quatro
 * vetores do volume e, se os dois recursos existirem, cria o objeto
 * (new de 0x3E0 bytes, construtor base + vtable própria). Devolve o objeto ou 0.
 *
 * A ordem dos quatro sw antes do jal FUN_00112988 depende do 0x10 em variável, do
 * do/while e da gravação do resultado dentro do argumento.
 */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[4][3]; } Mat34;

/* entrada de vtable do g++ 2.95: ajuste do this + função */
struct VE { s16 d; s16 i; void *f; };

typedef struct Obj {
    char *vt;           /* 0x000 */
} Obj;

typedef struct Vol {
    char p000[0x3D0];
    char *vt;           /* 0x3D0 */
    char p3D4[0xC];
} Vol;

/* local de 16 bytes com o resultado: fica no último slot do quadro (sp+0xE0) */
typedef struct VolRef { Vol *p; } __attribute__((aligned(16))) VolRef;


typedef V3 *(*PFV3)(void *);
typedef s32 (*PFI)(void *);

extern char D_003E6998[];
extern char D_003E6A50[];
extern char D_003E6A60[];
extern char D_003F9A58[];
extern char D_003C6F48[];

extern void *lib_memset(void *, s32, s32);    /* memset */
extern s32 lib_strlen(char *);                /* strlen */
extern char *lib_strncpy(char *, char *, s32); /* strncpy */
extern char *lib_strcat(char *, char *);      /* strcat */
extern void *lib_sprintf(void *, void *, s32); /* memcpy */
extern void FUN_00143018(Mat34 *, V3 *, s32);   /* V3 por valor no EABI */
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_0017c778(s32);                 /* operator new */
extern void ClothBase_construct(Vol *, void *, void *, Mat34 *, V3 *, V3 *, V3 *, V3 *, s32, s32, V3 *,
                         f32, f32, f32, f32);

static inline V3 *obj_pos(Obj *o)
{
    struct VE *e = (struct VE *)(o->vt + 0x8);
    return ((PFV3)e->f)((char *)o + e->d);
}

static inline s32 obj_ang(Obj *o)
{
    struct VE *e = (struct VE *)(o->vt + 0x18);
    return ((PFI)e->f)((char *)o + e->d);
}

static inline void mzero(Mat34 *m) { lib_memset(m, 0, sizeof(Mat34)); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

Vol *FUN_002c35f8(Obj *self)
{
    Mat34 m;
    char name[0x20];
    V3 p0;
    V3 p1;
    V3 p2;
    V3 p3;
    char n1[0x10];
    char n2[0x10];
    V3 zero;
    void *h1;
    void *h2;
    VolRef r;
    s32 lado;           /* hipótese: mesmo valor do argumento anterior */

    r.p = 0;
    mzero(&m);
    lib_memset(name, 0, 0x20);
    lib_strncpy(name, D_003E6998, lib_strlen(D_003E6998) - 3);
    lib_strcat(name, D_003F9A58);
    p0 = *obj_pos(self);
    FUN_00143018(&m, &p0, obj_ang(self));
    v3_set(&p0, 0.0f, -8.0f, 65.0f);
    v3_set(&p1, -3.0f, 2.5f, 64.5f);
    v3_set(&p2, -3.0f, 2.5f, 64.5f);
    lado = 0x10;
    v3_set(&p3, 6.0f, 8.0f, 64.0f);
    lib_sprintf(n1, D_003E6A50, 0x10);
    lib_sprintf(n2, D_003E6A60, 0x10);
    h1 = lump_get_entry(D_003E6998, n1, 1);
    if (h1 != 0) {
        h2 = lump_get_entry(D_003E6998, n2, 1);
        if (h2 != 0) {
            Vol *o;

do {
v3_set(&zero, 0.0f, 0.0f, 0.0f);
o = FUN_0017c778(0x3E0);
ClothBase_construct(o, h1, h2, &m, &p3, &p1, &p2, &p0, 0x10, (r.p = o, lado), &zero, 2.1f, 2.7f, -25.0f, 0.985f);
} while (0);
            o->vt = D_003C6F48;
        }
    }
    return r.p;
}
