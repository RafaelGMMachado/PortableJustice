#include "../include/function_names.h"
#include "../include/common.h"

extern s32 D_003EF478[];

typedef struct {
    s32 a;
    s32 *vtbl;
    s32 b;
} Obj;

void __si_type_info_construct(Obj *self, s32 a, s32 b) {
    if (self != 0) {
        self->a = a;
        self->vtbl = D_003EF478;
        self->b = b;
    }
}
