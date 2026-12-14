#include "../include/common.h"

/* Aplica ao alvo guardado no handle um efeito de raio 1000 e toca um som no ator (hipótese). */
typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct VObj {
    VEntry *vt;
} VObj;

typedef struct Item {
    s32 f0;
    s32 f4;
    VEntry *vt;
} Item;

typedef struct Handle {
    s32 h;
} Handle;

typedef struct Actor {
    VEntry *vt;
    char pad4[0xCC];
    Handle hD0;         /* 0xD0 */
} Actor;

extern char D_003EA9C8[];
extern char D_003EA9D8[];
extern VObj *FUN_0025a298(Handle *);
extern void FUN_0025a200(Handle *, void *);
extern void FUN_00174b78(Handle *);
extern void *FUN_0039d398(void);
extern void *FUN_0039c990(void);
extern void *FUN_0017b380(s32);
extern Item *FUN_0039d770(void *, Actor *, VObj *, f32);
extern void *FUN_00176f38(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);

typedef VObj *(*GetObjFn)(void *);
typedef s32 (*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, Item *);
typedef void (*DtorFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

static inline VObj *vobj(VObj *o, s32 off)
{
    VEntry *e = VENT(o, off);

    return ((GetObjFn)e->f)((char *)o + e->d);
}

static inline s32 List_add(VObj *l, Item *p)
{
    VEntry *e = VENT(l, 0x10);

    return ((AddFn)e->f)((char *)l + e->d, p);
}

static inline void aplica(Actor *self, VObj *alvo)
{
    Item *p = 0;

    {
        VObj *l = vobj(alvo, 0x150);
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        if (((FindFn)e->f)(o, FUN_0039d398()))
            goto apaga;
    }
    {
        VObj *l = vobj(alvo, 0x150);
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        if (((FindFn)e->f)(o, FUN_0039c990()))
            goto apaga;
    }
    p = FUN_0039d770(FUN_0017b380(0x44), self, alvo, 1000.0f);
    if (List_add(vobj((VObj *)self, 0x150), p))
        return;
apaga:
    if (p != 0) {
        VEntry *e = VENT(p, 0xA8);

        ((DtorFn)e->f)((char *)p + e->d, 3);
    }
}

void FUN_0030d738(void *unused, Actor *self)
{
    Handle h = { 0 };
    void *s;

    FUN_0025a200(&h, FUN_0025a298(&self->hD0));
    aplica(self, FUN_0025a298(&h));
    FUN_00174b78(&h);
    s = FUN_00176f38(D_003EA9C8, D_003EA9D8, 1);
    FUN_00106a88(0.1f, vobj(vobj(vobj((VObj *)self, 0x120), 0x40), 0x58), s, 0x803);
}
