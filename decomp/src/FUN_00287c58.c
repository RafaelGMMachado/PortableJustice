/* QueenBeeDronePistolEffect: aplica o dano do tiro; 30% se o alvo for do tipo D_003E45C8.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Info { char pad[8]; f32 damage; } Info;
typedef struct Res { char pad[0x2C]; char *name; } Res;
typedef struct Handle { void *p; } Handle;
typedef struct Owner { char pad[0x5C]; Handle h; } Owner;
typedef struct Effect { Owner *owner; Info *info; } Effect;

extern char D_003E45C8[];

extern s32 lib_strcasecmp(char *, char *);
extern void FUN_00163408(f32, f32, void *, void *, s32, s32, void *, void *, void *);
extern s32 handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);

static inline void h_init(Handle *h, void *src)
{
    h->p = 0;
    handle_set(h, handle_target(src));
}

void QueenBeeDronePistolEffect_v6(Effect *self, void *a1, void *a2, void *a3, void *a4)
{
    Handle h[1];
    f32 dmg = self->info->damage;
    char *name;

    h_init(h, &self->owner->h);
    name = ((Res *)handle_target(h))->name;
    list_free_all(h);
    if (lib_strcasecmp(name, D_003E45C8) == 0)
        dmg *= 0.3f;
    FUN_00163408(dmg, dmg, a2, a1, 0, 0, a3, a4, 0);
}
