/* FUN_00170dc8 (PlayerStateDeath): remove da lista os objetos em que a consulta virtual 5 devolve 1. Nomes sao hipoteses. */
typedef short s16; typedef int s32; typedef unsigned int u32;

typedef struct VEnt { s16 delta; s16 index; s32 (*fn)(void *, void *); } VEnt;
typedef struct Obj { char pad[0x64C]; VEnt *vt; } Obj;
typedef struct Node { s32 key; Obj *obj; } Node;
typedef struct List { s32 a; u32 n; } List;

extern Node *FUN_00386628(List *, u32);
extern void FUN_00170c10(List *, s32);

void FUN_00170dc8(List *self, void *arg) {
    u32 i;

    for (i = 0; i < self->n;) {
        Obj *o = FUN_00386628(self, i)->obj;

        if (o->vt[5].fn((char *)o + o->vt[5].delta, arg) == 1) {
            FUN_00170c10(self, FUN_00386628(self, i)->key);
        } else {
            i++;
        }
    }
}
