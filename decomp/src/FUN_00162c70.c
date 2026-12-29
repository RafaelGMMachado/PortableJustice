/* Desenha o fundo da fase (céu) em volta da câmera, girando com o tempo. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F7758, 8");
asm(".extern D_003F736C, 4");
asm(".extern D_003F7D24, 1");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct C4 { u16 r, g, b, a; } C4;
typedef struct Ent { char *name; void *data; s32 b; } Ent;

extern void *D_003FAC74;
extern s8 D_003F8534;
extern s32 D_003FAC64;
extern s32 D_003F736C;
extern s8 D_003F7D24;
extern C4 D_003F7758;
extern char D_003F7760[], D_003F76B0[];
extern V3 D_006BC8F0;

extern void *lib_memset(void *, s32, s32);
extern void FUN_00143508(Mat34 *, V3 *);
extern void FUN_00141bf0(void *, s32, s32);
extern void FUN_0017ea10(void);
extern void FUN_00172758(void);
extern void FUN_001726d8(C4 *);
extern void FUN_00172710(void);
extern Ent *FUN_00175d30(void *, char *, s32);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void mzero(Mat34 *m) { lib_memset(m, 0, sizeof(Mat34)); }

void FUN_00162c70(void)
{
    Mat34 m;
    V3 v;
    Ent *a;
    Ent *b;
    s32 i;

    if (D_003FAC74 && D_003F8534) {
        mzero(&m);
        FUN_00143508(&m, &D_006BC8F0);
        if (D_003FAC64)
            FUN_00141bf0(&m, 2, (s16)(D_003F736C % 65536 * 3));
        D_003F7D24 = 1;
        FUN_0017ea10();
        FUN_00172758();
        FUN_001726d8(&D_003F7758);
        FUN_00172710();
        i = 0;
        while ((a = FUN_00175d30(D_003FAC74, D_003F7760, i)) && (b = FUN_00175d30(D_003FAC74, D_003F76B0, i))) {
            v3_set(&v, 1000000.0f, 0.0f, 0.0f);
            gs_send_registers(a->data, b->data, 0, BYREF_ARG(v), &m, 0, -1, 0, 0);
            i++;
        }
        FUN_0017ea50();
        FUN_00172898();
    }
}
