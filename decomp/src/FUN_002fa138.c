#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Item {
    s32 f0;
    VEnt *vt;
} Item;

typedef struct Node {
    VEnt *vt;
} Node;

typedef struct Slot {
    char pad00[0x70];
    Node *node;
    char pad74[0x44];
} Slot;

typedef struct Self {
    const char *vt;
    char pad4[0x54];
    s8 cur;
    char pad59[3];
    Item **items;
    char pad60[0x100];
    const char *vt160;
    char m164[0x18];
    char m17C[0x70];
    char m1EC[0x20];
    char m20C[0x18];
    char m224[0x60];
    char m284[0x1BC];
    char m440[0x18];
    char m458[0x30];
    char m488[0x30];
    char m4B8[0x4C];
    char m504[4];
    char m508[4];
    char m50C[4];
} Self;

extern const char D_003C51B0[];
extern const char D_003C5750[];
extern s32 D_003F85F8;
extern Slot D_006C2D60[];

extern s32 FUN_001ccca8(s32);
extern void list_free_all(void *);
extern void StandardTarget_destroy(void *, s32);
extern void StandardEffects_destroy(void *, s32);
extern void StandardModel_destroy(void *, s32);
extern void StandardExternalForce_destroy(void *, s32);
extern void SimpleBehavior_destroy(void *, s32);
extern void TheKeyStateAttack_SpinAttack_v1(void *, s32);
extern void TheKeyStateAttack_ClawAttack_v1(void *, s32);
extern void TheKeyStateAttack_RapidFireAttack_v1(void *, s32);
extern void TheKeyStateAttack_StreamAttack_v1(void *, s32);
extern void TheKeyStateAttack_CheapshotAttack_v1(void *, s32);
extern void GameObject_destroy(Self *, s32);
extern void FUN_0017b3b0(Self *);

void boss_TheKey_destroy(Self *self, s32 flags)
{
    s32 i;

    self->vt = D_003C51B0;
    {
        Item *item = self->items[self->cur];
        VEnt *e = &item->vt[2];
        ((void (*)(void *))e->fn)((char *)item + e->delta);
    }
    for (i = 0; i < D_003F85F8; i++) {
        if (FUN_001ccca8(i) != 0) {
            Node *node = D_006C2D60[i].node;
            VEnt *e = &node->vt[16];
            ((void (*)(void *, f32))e->fn)((char *)node + e->delta, 1.0f);
        }
    }
    list_free_all(self->m50C);
    list_free_all(self->m508);
    list_free_all(self->m504);
    StandardTarget_destroy(self->m4B8, 2);
    StandardEffects_destroy(self->m488, 2);
    StandardModel_destroy(self->m458, 2);
    StandardExternalForce_destroy(self->m440, 2);
    SimpleBehavior_destroy(self->m284, 2);
    self->vt160 = D_003C5750;
    TheKeyStateAttack_SpinAttack_v1(self->m224, 2);
    TheKeyStateAttack_ClawAttack_v1(self->m20C, 2);
    TheKeyStateAttack_RapidFireAttack_v1(self->m1EC, 2);
    TheKeyStateAttack_StreamAttack_v1(self->m17C, 2);
    TheKeyStateAttack_CheapshotAttack_v1(self->m164, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
