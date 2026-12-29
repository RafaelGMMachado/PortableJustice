#include "../include/function_names.h"
typedef struct Slot {
    int a;
    int b;
    int c;
} Slot;

typedef struct Actor Actor;

typedef struct Item {
    char pad0[8];
    char *vt;
    int fC;
    float f10;
    Slot s0;
    Slot s1;
    Slot s2;
    Slot s3;
    Slot s4;
    Slot s5;
    Slot s6;
    Slot s7;
    Slot s8;
    Slot s9;
} Item;

extern char D_003B20F8[];
/* O construtor base ignora o segundo argumento; passá-lo é o que ordena o prólogo como no original. */
extern void Effect_construct(void *, Actor *);

static inline void SlotInit(Slot *s)
{
    s->a = 0;
    s->b = 0;
    s->c = 0;
}

Item *EffectConsoleScreen_construct(Item *self, Actor *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B20F8;
    SlotInit(&self->s0);
    SlotInit(&self->s1);
    SlotInit(&self->s2);
    SlotInit(&self->s3);
    SlotInit(&self->s4);
    SlotInit(&self->s5);
    SlotInit(&self->s6);
    SlotInit(&self->s7);
    SlotInit(&self->s8);
    SlotInit(&self->s9);
    self->fC = 1;
    self->f10 = 0.7f;
    return self;
}
