/* FUN_0033eb20: conta de volta o byte 0x60 do item visivel; 1 enquanto estiver ativo. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct {
    char pad0[0x28];
    s32 f28;
    char pad2C[0x58 - 0x2C];
    s64 flags;       /* 0x58 */
    s8 count;        /* 0x60 */
    char pad61[0x7C - 0x61];
    f32 f7C;
    char pad80[0x98 - 0x80];
    s32 f98;
    s32 f9C;
    s32 fA0;
} Widget;

s32 FUN_0033eb20(Widget *self)
{
    if ((self->flags & 0x60) && (self->f98 || self->fA0) && self->f7C > 0.0f) {
        if (self->f28) {
            if (self->count < 0) {
                self->count++;
                if (self->count < 0) {
                    return 1;
                }
            }
        } else {
            self->count++;
            return 1;
        }
    }
    return 0;
}
