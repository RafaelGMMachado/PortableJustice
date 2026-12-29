/* FUN_0030a080: destrutor de um objeto grande: avisa o item atual, destroi os membros em
 * ordem inversa e a base. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void *);
} VEnt;

typedef struct Item {
    s32 f0;
    VEnt *vt;
} Item;

typedef struct Self {
    char *vt;
    char pad4[0x54];
    s8 cur;
    char pad59[3];
    Item **items;
    char m60[0x18];
    char m78[0x28];
    char mA0[0x30];
    char mD0[0x28];
    char mF8[0xC];
    char m104[0x220];
    char *vt324;
    char m328[0x1C];
    char m344[0x18];
    char m35C[0x18];
    char m374[0x18];
    char m38C[0x18];
    char m3A4[0x18];
} Self;

extern char D_003C5E78[];
extern char D_003C65E8[];

extern void WMLeaderStateAttack_LeapAttack_v1(void *, s32);
extern void WMLeaderStateAttack_SlashAttack_v1(void *, s32);
extern void WMLeaderStateAttack_TailWhipAttack_v1(void *, s32);
extern void WMLeaderStateAttack_TailSpinAttack_v1(void *, s32);
extern void WMLeaderStateAttack_TailFlickAttack_v1(void *, s32);
extern void WMLeaderStateAttack_EyeBeamAttack_v1(void *, s32);
extern void SimpleBehavior_destroy(void *, s32);
extern void StandardEffects_destroy(void *, s32);
extern void list_free_all(void *);
extern void StandardModel_destroy(void *, s32);
extern void StandardTarget_destroy(void *, s32);
extern void StandardExternalForce_destroy(void *, s32);
extern void GameObject_destroy(Self *, s32);
extern void FUN_0017b3b0(Self *);

void boss_WMLeader_destroy(Self *self, s32 flags) {
    Item *item;
    VEnt *e;

    self->vt = D_003C5E78;
    item = self->items[self->cur];
    e = &item->vt[2];
    e->fn((char *)item + e->delta);
    self->vt324 = D_003C65E8;
    WMLeaderStateAttack_LeapAttack_v1(self->m3A4, 2);
    WMLeaderStateAttack_SlashAttack_v1(self->m38C, 2);
    WMLeaderStateAttack_TailWhipAttack_v1(self->m374, 2);
    WMLeaderStateAttack_TailSpinAttack_v1(self->m35C, 2);
    WMLeaderStateAttack_TailFlickAttack_v1(self->m344, 2);
    WMLeaderStateAttack_EyeBeamAttack_v1(self->m328, 2);
    SimpleBehavior_destroy(self->m104, 2);
    StandardEffects_destroy(self->mF8, 2);
    list_free_all(self->mD0);
    StandardModel_destroy(self->mA0, 2);
    StandardTarget_destroy(self->m78, 2);
    StandardExternalForce_destroy(self->m60, 2);
    GameObject_destroy(self, 0);
    if (flags & 1) {
        FUN_0017b3b0(self);
    }
}
