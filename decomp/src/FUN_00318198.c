/* Retira da lista os objetos marcados com o bit 0x800000 e desconta o contador. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node {
    struct Node *next;
    s32 pad4;
    s32 pad8;
    void *obj;
} Node;

typedef struct Self {
    char pad0[0x13C];
    s32 count;
    char pad140[0x15C - 0x140];
    Node *list;
} Self;

extern s32 FUN_002cb710(f32, Self *);
extern s64 actor_get_flags(void *);
extern void FUN_00174ae0(Node *);
extern void FUN_00135ee8(void *, s32);

void FUN_00318198(Self *self)
{
    Node *n;

    if (FUN_002cb710(1.0f, self) != 0) {
        n = self->list;
        while (n != 0) {
            void *o = n->obj;

            if (actor_get_flags(o) & 0x800000) {
                Node *cur = n;

                n = n->next;
                FUN_00174ae0(cur);
                FUN_00135ee8(o, 0);
                self->count--;
            } else {
                n = n->next;
            }
        }
    }
}
