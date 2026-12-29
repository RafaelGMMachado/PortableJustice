#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *out, void *ctx, s32 id);
extern char *FUN_0019d240(Str *s);
extern char *FUN_0019d248(Str *s);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void FUN_00259790(void *o, u32 bone, V3 *pos, V3 *dir);
extern s32 lib_strcmp(char *a, char *b);
extern void *FUN_0017b380(s32 size);
extern Obj *ActorProjectile_construct_0027bd50(void *self, void *owner, BYREF(V3) pos, BYREF(V3) aim, s32 weapon, void *parent);
extern char D_003E1F00[];

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* Comando de script: dispara um projetil do osso args[3] do ator (nomes sao hipoteses). */
s32 FUN_002614c8(void *ctx, s32 *args) {
    Handle h;
    Str name;
    V3 pos;
    V3 dir;
    void *mem;
    Obj *shot;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        FUN_0019d198(&name, ctx, args[2]);
        v3_zero(&pos);
        v3_zero(&dir);
        FUN_00259790(FUN_00393d48(&h), args[3], &pos, &dir);
        if (lib_strcmp(FUN_0019d248(&name), D_003E1F00) == 0) {
            mem = FUN_0017b380(0xD0);
            shot = ActorProjectile_construct_0027bd50(mem, FUN_00393d48(&h), BYREF_ARG(pos), BYREF_ARG(dir), 0, D_003E1F00);
        } else {
            mem = FUN_0017b380(0xD0);
            shot = ActorProjectile_construct_0027bd50(mem, FUN_00393d48(&h), BYREF_ARG(pos), BYREF_ARG(dir), 0, D_003E1F00);
        }
        if (shot != 0) {
            s64 fl = actor_get_flags(shot);
            FUN_00188fd0(shot, fl | (actor_get_flags(FUN_00393d48(&h)) & ((s64)0xF000 << 21)));
        }
    }
    return 0;
}
