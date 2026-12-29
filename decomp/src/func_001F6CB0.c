/* Preenche o pedido de uma bola de sombra presa a um membro do personagem: escolhe os ossos inicial e
 * final pelo herói (id) e pelo membro (part) e lê as posições. Devolve 0 se faltar algum osso. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { char pad[0x368]; s32 player; } Actor;
typedef struct { s32 hero; char pad[0xB4]; } Player;        /* 0xB8 bytes */
typedef struct {
    s32 part;       /* 0x00 */
    V3 from;        /* 0x04 */
    V3 to;          /* 0x10 */
    s32 start;      /* 0x1C */
    s32 end;        /* 0x20 */
} Shadow;

extern Player D_006C2D60[];
extern char D_003DA5D0[], D_003DA600[], D_003DA638[], D_003DA678[], D_003DA6A8[];
extern s64 actor_get_flags(Actor *);
extern s32 FUN_001f5c48(Actor *, s32, V3 *, s32 *);
extern void debug_print(s32, char *, ...);
extern void FUN_001488f8(char *, char *, f32, f32, f32, f32, f32, f32, f32, f32);
extern void FUN_00167ef8(char *, s32, s32, s32);

#define RANGE(a, b) { o->start = a; o->end = b; break; }

s32 func_001F6CB0(Actor *self, s32 part, Shadow *o)
{
    s32 hero = -1;
    s32 ok;

    if (actor_get_flags(self) & 0x100000)
        hero = D_006C2D60[self->player].hero;
    o->part = part;
    if (part != (s32)0x80000000) {
        switch (hero) {
        case 3:
            switch (part) {
            case 0x40: RANGE(0xB, 0x1D)
            case 0x100: RANGE(0xB, 0x10)
            case 0x80: RANGE(0x3D, 0x4F)
            case 0x200: RANGE(0x3D, 0x42)
            default:
                o->start = 0;
                o->end = 10;
                debug_print(0x800, D_003DA5D0, part);
                break;
            }
            break;
        case -1: case 0: case 1: case 2: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14:
            switch (part) {
            case 0x40: RANGE(0x1F, 0x33)
            case 0x100: RANGE(0x25, 0x2B)
            case 0x4: RANGE(0xF, 0x1B)
            case 0x10: RANGE(0xF, 0x13)
            case 0x80: RANGE(0x5A, 0x64)
            case 0x200: RANGE(0x5F, 0x64)
            case 0x8: RANGE(0x46, 0x4E)
            case 0x20: RANGE(0x46, 0x48)
            case 0x2: RANGE(0x6E, 0x73)
            case 0x1: RANGE(0x3D, 0x43)
            default:
                debug_print(0x800, D_003DA5D0, part);
                return 0;
            }
            break;
        }
    }
    if (!FUN_001f5c48(self, o->start, &o->from, &ok)) {
        debug_print(0x800, D_003DA600, o->start);
        if (part == (s32)0x80000000) {
            char msg[0x200];
            FUN_001488f8(msg, D_003DA638, (f32)o->start, (f32)o->end, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            FUN_00167ef8(msg, 0x5A, -1, 0);
        }
        return 0;
    }
    if (!FUN_001f5c48(self, o->end, &o->to, &ok)) {
        debug_print(0x800, D_003DA678, o->end, o->to);
        if (part == (s32)0x80000000) {
            char msg[0x200];
            FUN_001488f8(msg, D_003DA6A8, (f32)o->start, (f32)o->end, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            FUN_00167ef8(msg, 0x5A, -1, 0);
        }
        return 0;
    }
    return 1;
}
