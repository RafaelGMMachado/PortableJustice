/* FUN_002d7110: monta uma mensagem com handle, entrega ao objeto e, se o alvo tem a flag
 * e nao esta na tabela de handles, registra o alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Target {
    char pad0[0x2C];
    char *name;
} Target;

typedef struct Obj {
    char pad0[0x850];
    s32 f850;
} Obj;

typedef struct Handle { void *p; } Handle;

typedef struct Msg {
    Obj *from;
    s32 kind;
    Handle h;
    s32 extra;
    s32 type;
} Msg;

extern Handle D_006CBD60[4];
extern char D_003F9B08[];

extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern s32 lib_strcasecmp(char *, char *);
extern void FUN_00258ae8(Obj *, Msg *);
extern void FUN_00394208(Msg *, s32);
extern s32 FUN_002cb4b0(Obj *);
extern void FUN_002cc800(Obj *, Target *);
extern void FUN_002cb3a8(Obj *, s32);

static inline void msg_init(Msg *m, Obj *from, s32 kind, void *target) {
    m->from = from;
    m->kind = kind;
    m->h.p = 0;
    handle_set(&m->h, target);
    m->type = 1;
    m->extra = 0;
}

void boss_Brainiac_v26(Obj *self, s32 kind, Target *target) {
    Msg msg;
    s32 i;

    msg_init(&msg, self, kind, target);
    FUN_00258ae8(self, &msg);
    if (target != 0) {
        if (actor_get_flags(target) & ((s64)0x8000 << 18)) {
            for (i = 0; i < 4; i++) {
                if (target == handle_target(&D_006CBD60[i]) || lib_strcasecmp(target->name, D_003F9B08) == 0) {
                    FUN_00394208(&msg, 2);
                    return;
                }
            }
            if (FUN_002cb4b0(self)) {
                FUN_002cc800(self, target);
                FUN_002cb3a8(self, 2);
                self->f850 = 1;
            }
        }
    }
    FUN_00394208(&msg, 2);
}
