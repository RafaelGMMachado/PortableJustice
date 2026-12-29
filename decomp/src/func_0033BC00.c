#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u16 max;
    char padA[6];
    s64 *data;
} Tab33BC00;

typedef struct {
    char pad0[0x50];
    s32 count;
    char pad54[0x28];
    Tab33BC00 *tab;
} Obj33BC00;

void FShape_v13(Obj33BC00 *self, s64 v) {
    if (self->tab != 0 && self->tab->data != 0 && self->count < self->tab->max) {
        self->tab->f0 = 0;
        self->tab->data[self->count] = v;
        self->count++;
    }
}
