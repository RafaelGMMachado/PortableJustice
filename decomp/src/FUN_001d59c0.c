#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Owner {
    char pad0[0x1B4];
    char h1B4[4];
} Owner;

typedef struct Self {
    Owner *owner;
    char pad4[0xC];
    void *h10;
} Self;

s64 actor_get_flags(void *a0);
void FUN_00188fd0(void *a0, s64 a1);
void *handle_target(void *a0);
void handle_set(void *a0, void *a1);
void list_free_all(void *a0);
void FUN_001cd7e0(Owner *a0);

void PlayerStateJumpAutoHit_v2(Self *self) {
    void *h = &self->h10;

    FUN_001cd7e0(self->owner);
    if (self->h10 != 0) {
        if (actor_get_flags(handle_target(h)) & ((s64)0xA000 << 21)) {
            if (actor_get_flags(handle_target(h)) & 0x800000) {
                void *p = handle_target(h);
                FUN_00188fd0(p, actor_get_flags(handle_target(h)) | 0x800200);
            } else {
                void *p = handle_target(h);
                FUN_00188fd0(p, actor_get_flags(handle_target(h)) & ~0x200);
            }
        }
        handle_set(h, 0);
    }
    list_free_all(self->owner->h1B4);
}
