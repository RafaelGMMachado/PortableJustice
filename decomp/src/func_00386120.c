/* func_00386120: procura na tabela {id, valor} o par do id atual (D_003F7380) e o guarda no objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct Pair { s32 id; s32 value; } Pair;
typedef struct Obj { char pad0[0x54]; s32 id; s32 value; } Obj;

extern Pair D_003A54E8[];
extern s32 D_003F7380;

/* O ps2eeas completa os lacos curtos; o delay slot explicito evita o nop a mais do pad_short_loops. */
#ifdef __mips__
#define SLOT_INICIO() asm volatile(".set noreorder")
#define SLOT_FIM() asm volatile("nop\n\t.set reorder")
#else
#define SLOT_INICIO()
#define SLOT_FIM()
#endif

s32 GadsManagerImpl_v32(Obj *self, s32 id) {
    Pair *p;

    if (self->id == id) {
        return self->value;
    }
    p = D_003A54E8;
    if (p->value != 0) {
        if (p->id != D_003F7380) {
            do {
                p++;
                SLOT_INICIO();
                if (p->value == 0) {
                    goto none;
                }
                SLOT_FIM();
            } while (p->id != D_003F7380);
        }
        if (p->value != 0) {
            goto found;
        }
    }
none:
    return 0;
found:
    self->value = p->value;
    self->id = p->id;
    return p->value;
}
