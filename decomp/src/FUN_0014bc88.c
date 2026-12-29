/* FUN_0014bc88: cria um rastro/marca a partir de uma posição e um ângulo e, se pedido, registra
   o nó criado numa tabela de 16 vagas (hipótese). */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s8 on;       /* 0x00 */
    char *node;  /* 0x04 */
    s16 angle;   /* 0x08 */
    s32 timer;   /* 0x0C */
    f32 scale;   /* 0x10 */
} Slot;

extern Slot D_00561910[16];
extern f32 FUN_00142c98(s32 angle);
extern f32 FUN_00142d50(s32 angle);
extern char *floor_sprite_add(V3 *pos, V3 *a, V3 *b, s32 arg);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 findSlot(void) {
    s32 i = 0;

    for (i = 0; i < 16; i++) {
        if (D_00561910[i].node == 0) break;
    }
    return i;
}

void floor_sprite_add_rotated(BYREF_PARAM(V3, pos), s16 angle, s32 arg, s32 on, s32 height, f32 scale)
{ BYREF_LOCAL(V3, pos)
    V3 a;
    V3 b;
    char *node;

    v3_set(&a, FUN_00142c98(angle) * scale, FUN_00142d50(angle) * scale, (f32)height * scale);
    v3_set(&b, -FUN_00142d50(angle) * scale, FUN_00142c98(angle) * scale, (f32)height * scale);
    node = floor_sprite_add(&pos, &a, &b, arg);
    if (node != 0 && on != 0) {
        s32 i = findSlot();

        if (i < 16) {
            D_00561910[i].node = node + 0x10;
            D_00561910[i].timer = 0;
            D_00561910[i].scale = scale;
            D_00561910[i].angle = angle;
            D_00561910[i].on = on;
        }
    }
}
