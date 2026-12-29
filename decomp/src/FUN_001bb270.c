/* FUN_001bb270: junta os objetos cuja caixa toca a caixa dada, descendo a árvore de divisão */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj {
    u8 pad0[8];
    V3 lo;
    V3 hi;
    u8 pad20[4];
    s32 flags;
    u8 pad28[0x14];
} Obj;
typedef struct Tree {
    s32 pad0;
    s16 *root;
    u8 pad8[0x1C];
    Obj *objs;
} Tree;

/* No EE a struct por valor chega como ponteiro, e quem chama passa um ponteiro; no i386 ela iria na pilha. */
#ifdef __mips__
void FUN_001bb270(Tree *tree, V3 lo, V3 hi, Obj **out, s32 cap)
{
#else
void FUN_001bb270(Tree *tree, V3 *low, V3 *high, Obj **out, s32 cap)
{
    V3 lo = *low, hi = *high;
#endif
    s16 *stack[16];
    s16 *node;
    s32 n;
    s32 axis, count;
    s32 flags;
    V3 *phi = &hi;

    *out = 0;
    n = 1;
    stack[0] = tree->root;
    do {
        n--;
        node = stack[n];
        flags = *node;
        if (flags & 0x8000) {
            axis = (u16)*node & 0xFFF;
            node++;
            if (flags & 0x4000) {
                s32 split1, split2;
                split1 = (node[0] | (node[1] << 16)) * 4;
                node += 2;
                split2 = node[0] | (node[1] << 16);
                node += 6;
                if (((f32 *)&lo)[axis] <= (f32)split1)
                    stack[n++] = node + 1;
                if ((f32)(split2 * 4) <= ((f32 *)phi)[axis])
                    stack[n++] = node + *node;
            }
        } else {
            node++;
            for (count = flags; count != 0; count--) {
                Obj *o = &tree->objs[(u16)*node++];
                if ((o->flags & 0x80)
                    && o->lo.x <= phi->x && o->hi.x >= lo.x
                    && o->lo.y <= phi->y && o->hi.y >= lo.y
                    && o->lo.z <= phi->z && o->hi.z >= lo.z) {
                    *out++ = o;
                    if (--cap == 1)
                        goto done;
                }
            }
        }
    } while (n > 0);
done:
    *out = 0;
}
