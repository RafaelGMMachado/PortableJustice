#include "../include/function_names.h"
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
extern VObj *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern void list_free_all(Handle *);
extern void *EffectLaserVision_type(void);
extern void *boss_EffectPersistantLightningBolt_type(void);
extern void *FUN_0017b380(s32);
extern Item *EffectLaserVision_construct(void *, Actor *, VObj *, f32);
extern void *lump_get_entry(char *, char *, s32);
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

        if (((FindFn)e->f)(o, EffectLaserVision_type()))
            goto apaga;
    }
    {
        VObj *l = vobj(alvo, 0x150);
        VEntry *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        if (((FindFn)e->f)(o, boss_EffectPersistantLightningBolt_type()))
            goto apaga;
    }
    p = EffectLaserVision_construct(FUN_0017b380(0x44), self, alvo, 1000.0f);
    if (List_add(vobj((VObj *)self, 0x150), p))
        return;
apaga:
    if (p != 0) {
        VEntry *e = VENT(p, 0xA8);

        ((DtorFn)e->f)((char *)p + e->d, 3);
    }
}

void WMLeaderStateAttack_EyeBeamAttack_v2(void *unused, Actor *self)
{
    Handle h = { 0 };
    void *s;

    handle_set(&h, handle_target(&self->hD0));
    aplica(self, handle_target(&h));
    list_free_all(&h);
    s = lump_get_entry(D_003EA9C8, D_003EA9D8, 1);
    FUN_00106a88(0.1f, vobj(vobj(vobj((VObj *)self, 0x120), 0x40), 0x58), s, 0x803);
}
