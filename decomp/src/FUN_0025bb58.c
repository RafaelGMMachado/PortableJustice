/* FUN_0025bb58: comando de script: ajusta tempo e valor de uma das 4 entradas de um recurso. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char s[0x110]; } __attribute__((aligned(16))) Name;
typedef struct { f32 time; s16 value; } Ent;
typedef struct { char pad00[0x14]; Ent e[4]; } Res;

asm(".extern D_003F9208, 8");
extern char D_003F9208[8];
asm(".extern D_003F9210, 8");
extern char D_003F9210[8];
extern char D_003E19D0[];
extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(Name *out, void *ctx, s32 id);
extern char *FUN_0019d248(Name *n);
extern char *FUN_0019d240(Name *n);
extern Res *lump_get_entry(char *group, char *name, s32 warn);
extern void FUN_0019d250(Name *n, char *suffix);
extern char *lib_strchr(char *s, s32 c);

static inline void name_make(Name *n, void *ctx, s32 id, char *suffix)
{
    char *dot;

    FUN_0019d198(n, ctx, id);
    dot = lib_strchr(n->s, 0x2E);
    if (dot != 0) {
        *dot = 0;
    }
    FUN_0019d250(n, suffix);
}

s32 FUN_0025bb58(void *ctx, s32 *args)
{
    Name group;
    Name name;
    f32 time;
    u32 n;
    s32 value;

    name_make(&group, ctx, args[1], D_003F9208);
    name_make(&name, ctx, args[2], D_003F9210);
    n = args[3];
    value = args[4];
    time = (f32)args[5] / 60.0f;
    if (n < 4) {
        Res *res = lump_get_entry(FUN_0019d248(&group), FUN_0019d248(&name), 1);

        if (res != 0) {
            res->e[n].time = time;
            res->e[n].value = value;
        } else {
            char *fmt = D_003E19D0;

            debug_print(4, fmt, FUN_0019d240(&group), FUN_0019d240(&name));
        }
    }
    return 0;
}
