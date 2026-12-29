/* FUN_002abc78: construtor derivado de FUN_002c0f90 (posicao por valor); cria um objeto no handle +0xD8 e liga a flag 0x04000000 nele. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s32 id;
} Handle;

typedef struct {
    void *vtbl;      /* 0x00 */
    s16 kind;        /* 0x04 */
    char pad6[0xCC - 6];
    s32 fCC;         /* 0xCC */
    char padD0[8];
    Handle h;        /* 0xD8 */
    s32 fDC;         /* 0xDC */
} Obj;

extern void Swingable_construct(Obj *self, void *owner, V3 *pos, char **env);
extern void handle_set(Handle *h, void *src);
extern void *handle_target(Handle *h);
extern void *FUN_001846f0(char *name, V3 *pos, s16 kind, s32 d);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void FUN_00181d58(void *o);
extern char D_003C1920[];
extern char D_003E5888[];

static inline void handle_init(Handle *h, void *src) {
    h->id = 0;
    handle_set(h, src);
}

Obj *TorcheLamp_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), char **env) { BYREF_LOCAL(V3, pos)
    void *o;

    Swingable_construct(self, owner, &pos, env);
    self->vtbl = D_003C1920;
    handle_init(&self->h, 0);
    self->fDC = 0;
    handle_set(&self->h, FUN_001846f0(D_003E5888, &pos, self->kind, 0));
    o = handle_target(&self->h);
    FUN_00188fd0(o, actor_get_flags(handle_target(&self->h)) | 0x04000000);
    FUN_00181d58(handle_target(&self->h));
    self->fCC = 0;
    return self;
}
