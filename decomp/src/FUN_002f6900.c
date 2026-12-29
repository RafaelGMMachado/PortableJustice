/* FUN_002f6900: construtor de classe derivada (base FUN_002c0190). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *vtbl;             /* 0x000 */
    char pad4[0x484];
    s32 f488;               /* 0x488 */
    s32 f48C;
    s32 f490;
    char pad494[0xC];
    s32 f4A0;
    s32 pad4A4;
    s32 f4A8;
    char pad4AC[8];
    s32 f4B4;
    s32 f4B8;
    s32 f4BC;
    s32 f4C0;
    s32 f4C4;
    s32 f4C8;
    s32 f4CC;
    V3 v4D0;                /* 0x4D0 */
    char pad4DC[0x10];
    V3 v4EC;                /* 0x4EC */
    V3 v4F8;                /* 0x4F8 */
    V3 v504;                /* 0x504 */
    char pad510[8];
    V3 v518;                /* 0x518 */
    char pad524[8];
    V3 v52C[3];             /* 0x52C */
    void *f550;             /* 0x550 */
    void *f554;
    char s558[0x44];        /* 0x558 */
    char s59C[0x44];        /* 0x59C */
} Obj;

extern void ScriptActor_construct(Obj *self, void *owner, BYREF(V3) pos, s16 kind, s32 arg5);
extern char *FUN_001a5ad0(char *self, char *a, char *b);
extern void *FUN_0017b380(s32 size);
extern void *boss_Reticle_construct(void *mem);
extern void *lump_get_entry(char *a, char *b, s32 c);
extern s32 FUN_0013bc30(Obj *self, s32 a, s32 b, s32 c);
extern char D_003C5040[];
extern char D_003E8D20[];
extern char D_003E8DE8[];
extern char D_003E8E18[];
extern char D_003E8E30[];
extern s32 D_003F7DC8;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj *boss_QueenBee_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s16 kind, s32 arg5) { BYREF_LOCAL(V3, pos)
    ScriptActor_construct(self, owner, BYREF_ARG(pos), kind, arg5);
    self->f488 = 0;
    self->f48C = 0;
    self->f490 = 0;
    self->vtbl = D_003C5040;
    self->f4A0 = 0;
    self->f4A8 = 0;
    self->f4B4 = 0;
    self->f4B8 = 0;
    self->f4BC = 0;
    self->f4C0 = 0;
    self->f4C4 = 0;
    self->f4C8 = 0;
    self->f4CC = 0;
    v3_set(&self->v4D0, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v4EC, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v4F8, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v504, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v518, 0.0f, 0.0f, 0.0f);
    {
        V3 *p = self->v52C;
        s32 n = 2;

        do {
            v3_set(p, 0.0f, 0.0f, 0.0f);
            p++;
            n--;
        } while (n != -1);
    }
    FUN_001a5ad0(self->s558, D_003E8D20, D_003E8E18);
    FUN_001a5ad0(self->s59C, D_003E8D20, D_003E8E30);
    self->f550 = boss_Reticle_construct(FUN_0017b380(0xC0));
    self->f554 = lump_get_entry(D_003E8D20, D_003E8DE8, 1);
    FUN_0013bc30(self, 0, 0, 0);
    D_003F7DC8 = 1;
    return self;
}
