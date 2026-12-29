/* Libera o item cujo identificador esta na faixa do objeto, avisa o sistema de texturas e o
   observador global. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { u32 id; s32 alt; } Item;
typedef struct { char pad[0x50]; u32 first; u32 last; } Self;

extern Obj *D_003F81D0;
extern Obj *D_003F7540;
asm(".extern D_003F7540, 4");

extern void string_manager_create(void);
extern void gads_manager_create(void);
extern void FUN_0015b448(Obj *mgr, Item *item, s32 flag);
extern Obj *FUN_0038c868(void);

static inline void h_call(s32 n, u32 a, s32 b)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    {
        struct VEnt *e_ = &D_003F81D0->vt[n];
        ((void (*)(void *, u32, s32))e_->fn)((char *)D_003F81D0 + e_->delta, a, b);
    }
}

static inline Obj *texmgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void h_item(s32 n, Item *it, s32 b)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    {
        struct VEnt *e_ = &D_003F81D0->vt[n];
        ((void (*)(void *, u32, s32))e_->fn)((char *)D_003F81D0 + e_->delta, it->id, b);
    }
}

s32 FUN_00386218(Self *self, Item *item)
{
    u32 id;
    Obj *obs;

    if (item != 0) {
        id = item->id;
        if (id >= self->first && self->last >= id) {
            if (item->alt != 0)
                h_item(12, item, 0);
            else
                h_call(11, id, 0);
            FUN_0015b448(texmgr(), item, 1);
            obs = FUN_0038c868();
            {
                struct VEnt *e = &obs->vt[14];
                ((void (*)(void *, Item *))e->fn)((char *)obs + e->delta, item);
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
