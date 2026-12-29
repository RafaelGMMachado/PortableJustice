#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64_ __attribute__((mode(DI)));

typedef struct {
    s16 delta;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct {
    VEnt *vt;
} Base;

typedef struct {
    u8 pad0[0x6C];
    void *actor;
    u8 pad70[0xB8 - 0x70];
} Player;

typedef struct { void *actor; u8 pad[0xB8 - sizeof(void *)]; } Slot;
typedef struct { u8 pad[0x6C]; Slot s[2]; } Game;
extern Game D_006C2D60;
extern u32 D_003F7278;
extern s64_ actor_get_flags(void *actor);
extern s32 FUN_001ccca8(s32 player);
extern void handle_set(void *handle, void *obj);

#define VSELF(o, i) ((char *)(o) + (o)->vt[i].delta)

static inline s32 lt(s32 a, s32 b) { return a < b; }
static inline void **actor_slot(s32 i) { Game *g = &D_006C2D60; Slot *s = g->s; return &s[i].actor; }
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline Base *get36(Base *b) { return b->vt[36].fn(VSELF(b, 36)); }
static inline Base *get9(Base *b) { return b->vt[9].fn(VSELF(b, 9)); }
static inline Base *get6(Base *b) { return b->vt[6].fn(VSELF(b, 6)); }

void FUN_002cc608(Base *self)
{
    Base *h = get6(get6(get9(get36(self))));
    u8 i = lt((s32)(rnd() % 100), 50) ^ 1;
    s32 j;
    void **slot = actor_slot(i);
    void **slot2;

    j = i ^ 1;
    if (*slot != 0 && !(actor_get_flags(*slot) & 0x800000) && !FUN_001ccca8(i)) {
        handle_set(h, *slot);
        return;
    }
    slot2 = actor_slot(j);
    if (*slot2 != 0 && !(actor_get_flags(*slot2) & 0x800000) && !FUN_001ccca8(j)) {
        handle_set(h, *slot2);
    }
}
