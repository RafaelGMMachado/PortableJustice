/* FUN_00277ba8: diz se o objeto pode ser usado como alvo: 0 sem a flag, 2 para os nomes
 * excluidos, senao o bit 0 do campo 0x1D0. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj {
    char p0[0x2C];
    char *name;             /* 0x02C */
    char p30[0x1A0];
    s64 state;              /* 0x1D0 */
} Obj;

extern s64 actor_get_flags(void *o);
extern s32 lib_strcasecmp(const char *a, const char *b); /* strcmp */
extern char *FUN_001889d8(Obj *self, const char *key, s32 def);
extern char D_003E3B28[];
extern char D_003E3B38[];
extern char D_003E3B48[];
extern char D_003E3B58[];
extern char D_003F9738[];
extern char D_003E3B68[];
extern char D_003E3B78[];
extern char D_003E3B88[];
extern char D_003E3B98[];
extern char D_003E3BA8[];
extern char D_003E3BB8[];
extern char D_003E3BC8[];
extern char D_003E3BD8[];
extern char D_003E3BE8[];
extern char D_003E3BF8[];
extern char D_003F9740[];
extern char D_003F9748[];
extern char D_003F9750[];
extern char D_003F9758[];
extern char D_003F9760[];
extern char D_003E3C08[];
extern char D_003E3C18[];

static inline s32 named(Obj *self, const char *s) {
    return lib_strcasecmp(self->name, s) == 0;
}

#define PROP() FUN_001889d8(self, D_003F9740, 0)

s64 FUN_00277ba8(Obj *self) {
    if ((actor_get_flags(self) & 0x80000) == 0) {
        return 0;
    }
    if (self->name != 0) {
        if (named(self, D_003E3B28) || named(self, D_003E3B38) || named(self, D_003E3B48) ||
            named(self, D_003E3B58) || named(self, D_003F9738) || named(self, D_003E3B68) ||
            named(self, D_003E3B78) || named(self, D_003E3B88) || named(self, D_003E3B98) ||
            named(self, D_003E3BA8) || named(self, D_003E3BB8) || named(self, D_003E3BC8) ||
            named(self, D_003E3BD8) || named(self, D_003E3BE8)) {
            return 2;
        }
        if (named(self, D_003E3BF8) && lib_strcasecmp(PROP(), D_003F9748) == 0) {
            return 2;
        }
        if ((named(self, D_003E3BF8) && lib_strcasecmp(PROP(), D_003F9750) == 0) ||
            (named(self, D_003F9758) && lib_strcasecmp(PROP(), D_003F9760) == 0) || named(self, D_003E3C08) ||
            named(self, D_003E3C18)) {
            return 2;
        }
    }
    return self->state & 1;
}
