#include "../include/function_names.h"
#include "../include/common.h"

/* Construtor da câmera: zera os vetores, constrói os 75 itens e liga o modo inicial. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Item { char b[40]; } Item;
typedef struct Camera {
    V3 v0, v1, v2, v3;      /* 0x000 */
    char pad30[200];
    s32 fF8;                /* 0x0f8 */
    s32 fFC;
    V3 v100;                /* 0x100 */
    char pad10C[72];
    V3 v154, v160, v16C, v178, v184; /* 0x154 */
    Item items[75];         /* 0x190 */
} Camera;

extern void FUN_00109678(Item *);
extern void debug_print(s32, const char *, ...);
extern void FUN_00109ca8(Camera *, s32, s32);
extern void FUN_001097c0(Camera *, s32, s32, s32);
extern char D_003C9968[];

static inline V3 *v3_init(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    return v;
}

Camera *FUN_00109690(Camera *c) {
    Item *p;
    s32 n;

    v3_init(&c->v0);
    v3_init(&c->v1);
    v3_init(&c->v2);
    v3_init(&c->v3);
    v3_init(&c->v100);
    v3_init(&c->v154);
    v3_init(&c->v160);
    v3_init(&c->v16C);
    v3_init(&c->v178);
    v3_init(&c->v184);
    p = c->items;
    for (n = 74; n != -1; n--) {
        FUN_00109678(p);
        p++;
    }
    debug_print(2, D_003C9968);
    FUN_00109ca8(c, 1, 0);
    FUN_001097c0(c, 1, 1, -8192);
    c->fF8 = 0;
    return c;
}
