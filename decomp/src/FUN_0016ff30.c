#include "../include/function_names.h"
#include "../include/common.h"

/* Fabrica de um objeto de 0x670 bytes (projetil ou efeito), registrado na lista D_003F7AE0 (hipotese). */
struct VEnt__FUN_0016ff30 {
    s16 d;
    s16 idx;
    void (*fn)(void *self, void *arg);
};
struct Obj__FUN_0016ff30 {
    char p0[0x64C];
    char *vt;
};
extern s32 D_003F7AE0;
extern void *FUN_0017c778(s32 size);
extern struct Obj__FUN_0016ff30 *HUDTimerMessage_construct(void *mem);
extern void FUN_0016fe40(struct Obj__FUN_0016ff30 *o, s32 a, s32 b, s32 c);
extern void FUN_0016fe68(struct Obj__FUN_0016ff30 *o, void *owner, s32 v);
extern void FUN_0016b8c8(struct Obj__FUN_0016ff30 *o, void *v);
extern void FUN_0016ba78(struct Obj__FUN_0016ff30 *o, f32 t);
extern void FUN_00170650(s32 list, struct Obj__FUN_0016ff30 *o);

struct Obj__FUN_0016ff30 *FUN_0016ff30(void *owner, void *pos, void *arg)
{
    struct Obj__FUN_0016ff30 *o;
    struct VEnt__FUN_0016ff30 *e;

    o = HUDTimerMessage_construct(FUN_0017c778(0x670));
    FUN_0016fe40(o, 0x5F, 0x54, 0x26);
    FUN_0016fe68(o, owner, 1);
    FUN_0016b8c8(o, pos);
    e = (struct VEnt__FUN_0016ff30 *)(o->vt + 0x38);
    e->fn((char *)o + e->d, arg);
    FUN_0016ba78(o, -1.0f);
    FUN_00170650(D_003F7AE0, o);
    return o;
}
