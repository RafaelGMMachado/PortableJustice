/* Fabrica: cria o item (FUN_0012caa8, 0x18 bytes) e poe na lista do ator; marca 3 flags. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE__FUN_0012c990 {
    s16 d;
    s16 pad;
    void *(*get)(void *);
} VE__FUN_0012c990;

typedef struct VQ__FUN_0012c990 {
    s16 d;
    s16 pad;
    s32 (*call)(void *, void *);
} VQ__FUN_0012c990;

typedef struct VD__FUN_0012c990 {
    s16 d;
    s16 pad;
    void (*destroy)(void *, s32);
} VD__FUN_0012c990;

typedef struct VObj__FUN_0012c990 {
    char *vtbl;
    char pad4[0x3E8 - 4];
    s32 f3E8;
    s32 f3EC;
    s32 f3F0;
    char pad3F4[0x400 - 0x3F4];
    s32 f400;
} VObj__FUN_0012c990;

typedef struct Item__FUN_0012c990 {
    char pad000[8];
    char *vtbl;
} Item__FUN_0012c990;

extern void *EffectTeleport_type(void);
extern void *FUN_0017b380(s32);
extern Item__FUN_0012c990 *EffectTeleport_construct(void *, VObj__FUN_0012c990 *);
extern s64 actor_get_flags(VObj__FUN_0012c990 *);

static inline VObj__FUN_0012c990 *get_owner(VObj__FUN_0012c990 *self)
{
    VE__FUN_0012c990 *e = (VE__FUN_0012c990 *)(self->vtbl + 0x150);
    return e->get((char *)self + e->d);
}

static inline void delete_item(Item__FUN_0012c990 *item)
{
    if (item) {
        VD__FUN_0012c990 *e = (VD__FUN_0012c990 *)(item->vtbl + 0xA8);
        e->destroy((char *)item + e->d, 3);
    }
}

s32 FUN_0012c990(VObj__FUN_0012c990 *self)
{
    Item__FUN_0012c990 *item = 0;
    VObj__FUN_0012c990 *o = get_owner(self);
    VQ__FUN_0012c990 *e = (VQ__FUN_0012c990 *)(o->vtbl + 0x20);
    char *thisp = (char *)o + e->d;

    if (!e->call(thisp, EffectTeleport_type())) {
        VObj__FUN_0012c990 *p;
        VQ__FUN_0012c990 *q;

        item = EffectTeleport_construct(FUN_0017b380(0x18), self);
        p = get_owner(self);
        q = (VQ__FUN_0012c990 *)(p->vtbl + 0x10);
        if (q->call((char *)p + q->d, item)) {
            if (actor_get_flags(self) & 0x100000) {
                self->f400 = 1;
                self->f3F0 = 1;
                self->f3E8 = 1;
            }
            return 1;
        }
    }
    delete_item(item);
    return 0;
}
