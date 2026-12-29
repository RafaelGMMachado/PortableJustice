/* FUN_001aa750: grava o valor do poder cujo nome e igual a name. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 id;
    s32 value;
} Slot;

typedef struct {
    char pad0[0x8C];
    Slot slots[1];
} Hero;

typedef struct {
    char pad0[0x100];
    char name[1];
} Power;

extern s32 FUN_001cd0c0(Hero *hero);
extern Power *FUN_0019f950(s32 id);
extern s32 lib_strcasecmp(const char *a, const char *b);

static inline Slot *slot_at(Hero *self, s32 i)
{
    return &self->slots[i];
}

void FUN_001aa750(Hero *self, const char *name, u8 value)
{
    s32 i = 0;
    s32 n = FUN_001cd0c0(self);

    for (; i < n; i++) {
        Power *p;

        p = FUN_0019f950(slot_at(self, i)->id);
        if (p && lib_strcasecmp(p->name, name) == 0) {
            self->slots[i].value = value;
            break;
        }
    }
}
