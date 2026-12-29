#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Owner {
    char pad0[0xAC];
    u8 fAC;
    char padAD[0x1B4 - 0xAD];
    char h1B4[0x78C - 0x1B4];
    s32 f78C;
} Owner;

typedef struct Self {
    Owner *owner;
    char pad4[4];
    s32 f8;
    char padC[0x18 - 0xC];
    void *h18;
    void *h1C;
    char pad20[4];
    s32 f24;
    s32 f28;
    char pad2C[0x47 - 0x2C];
    u8 f47;
} Self;

s64 actor_get_flags(void *a0);
static inline s32 ne(s32 a, s32 b) { return a != b; }
void FUN_00188fd0(void *a0, s64 a1);
void *handle_target(void *a0);
void handle_set(void *a0, void *a1);
void list_free_all(void *a0);
extern s32 D_003F736C;
extern s32 D_006C2ED0[];

void PlayerStateAttack_v2(Self *self) {
    void *h = &self->h1C;
    Owner *o;

    if (self->h1C != 0 && ne(self->owner->f78C, 7) && !(actor_get_flags(handle_target(h)) & 0x800000)) {
        void *p = handle_target(h);
        FUN_00188fd0(p, actor_get_flags(handle_target(h)) & ~0x200);
    }
    list_free_all(self->owner->h1B4);
    o = self->owner;
    if (o->f78C == 12 && D_003F736C < self->f8) {
        o->fAC = o->fAC - 1;
    }
    self->f24 = 0;
    self->f28 = 0;
    D_006C2ED0[0] = 0;
    self->f47 = 0;
    handle_set(&self->h18, 0);
}
