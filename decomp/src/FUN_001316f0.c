#include "../include/function_names.h"
typedef struct VEntry {
    short d;
    short pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

typedef struct Actor {
    VEntry *vt;
    char pad4[0x68];
    int f6C;
} Actor;

typedef struct Item {
    char pad0[8];
    char *vt;
    unsigned char flags;
    char padD[3];
    int f10;
    int f14;
    int f18;
    int f1C;
} Item;

extern char D_003B3A38[];
extern struct { int v; } D_003F736C;
/* O construtor base ignora o segundo argumento; passá-lo é o que ordena o prólogo como no original. */
extern void Effect_construct(void *, Actor *);

typedef Obj *(*GetFn)(void *);
typedef void (*SetFn)(void *, int);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

static inline Obj *GetAnim(Actor *a)
{
    return ((GetFn)VENT(a, 0x138)->f)((char *)a + VENT(a, 0x138)->d);
}

static inline void SetMode(Obj *o, int mode)
{
    ((SetFn)VENT(o, 0x48)->f)((char *)o + VENT(o, 0x48)->d, mode);
}

Item *EffectBatmanBlock_construct(Item *self, Actor *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B3A38;
    self->flags = (self->flags | 1) & 0xF1;
    SetMode(GetAnim(actor), 2);
    self->f10 = D_003F736C.v + 2;
    self->f14 = D_003F736C.v + 4;
    self->f18 = D_003F736C.v + 6;
    self->f1C = D_003F736C.v + 8;
    actor->f6C = 1;
    return self;
}
