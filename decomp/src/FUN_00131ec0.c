/* FUN_00131ec0: construtor: base FUN_0011b358, liga o bit 0 de +0xC e resolve 2 handles do ator. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;

typedef struct {
    s16 off;
    s16 pad;
    void *ti;
} VT0;

typedef struct {
    u8 pad0[0x260];
    void **unk260;
} Actor131EC0;

typedef struct {
    u8 pad0[8];
    void *vtbl;    /* 0x08 */
    u8 flags;      /* 0x0C */
    u8 padD[3];
    void *unk10;   /* 0x10 */
    void *unk14;   /* 0x14 */
} Obj131EC0;

extern void Effect_construct(Obj131EC0 *self, void *actor);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void *lump_get_entry(void *mgr, const char *name, s32 arg2);
extern void Player_type(void);
extern void GameObject_type(void);
extern char D_003B3980[];
extern char D_003CAFC0[];
extern char D_003CAFD0[];

static inline void *dcast(char *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = *(VT0 **)p;
    return lib_dynamic_cast(vt->ti, (void *)Player_type, 1, p + vt->off, (void *)GameObject_type, p);
}

Obj131EC0 *EffectGlanternBlock_construct(Obj131EC0 *self, char *actor)
{
    void *mgr;

    Effect_construct(self, actor);
    self->vtbl = D_003B3980;
    self->unk10 = 0;
    self->flags |= 1;
    self->unk14 = 0;
    mgr = *((Actor131EC0 *)dcast(actor))->unk260;
    self->unk10 = lump_get_entry(mgr, D_003CAFC0, 1);
    self->unk14 = lump_get_entry(mgr, D_003CAFD0, 1);
    return self;
}
