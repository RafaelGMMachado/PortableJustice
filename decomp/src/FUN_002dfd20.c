/* FUN_002dfd20: decide se a entidade vale como alvo, conforme ela ser a principal e o nome dela. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Ent { u8 p0[0x2C]; char *name; } Ent;
typedef struct Obj { u8 p0[0x180]; s32 any; u8 p184[4]; s32 mine; } Obj;

extern struct { Ent *p[2]; } D_003F9AB0;
#define G D_003F9AB0.p[0]
extern char D_003E7DF0[];
extern s32 lib_strcasecmp(char *, char *);

s32 boss_PortalBall_v25(Obj *self, Ent *e) {
    s32 isMain = e == G;

    if (self->mine && isMain) return 1;
    if (self->any) {
        if (isMain) return 0;
    } else {
        if (!isMain) goto zero;
    }
    return lib_strcasecmp(e->name, D_003E7DF0) != 0;
zero:
    return 0;
}
