#include "../include/function_names.h"
#include "../include/common.h"

/* Texto lido dos argumentos do script. */
typedef struct { char s[0x104]; } Str;

extern Str *FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d240(Str *);
extern char *FUN_0019d248(Str *);
/* Registro da tabela de heróis (0xB8 bytes). */
typedef struct {
    /* 0x00 */ u32 id;
    /* 0x04 */ u8 pad04[0x6C - 0x04];
    /* 0x6C */ char *name;
    /* 0x70 */ u8 pad70[0xB8 - 0x70];
} Hero;

extern Hero D_006C2D60[];
extern void debug_print(s32, const char *, ...);
extern s32 lib_strcasecmp(const char *, const char *);
extern char *FUN_00184158(char *);
extern char *FUN_00253db8(char *);
extern const char D_003F9250[];
extern const char D_003F9258[];
extern const char D_003F9260[];
extern const char D_003E1EA0[];

/* Comando de script: objeto do herói 0, do herói 1 ou o objeto com o nome dado. */
char *FUN_00260238(void *amx, s32 *args)
{
    Str s;

    FUN_0019d198(&s, amx, args[1]);
    if (lib_strcasecmp(FUN_0019d248(&s), D_003F9250) == 0 || lib_strcasecmp(FUN_0019d248(&s), D_003F9258) == 0) {
        return FUN_00253db8(D_006C2D60[0].name);
    } else if (lib_strcasecmp(FUN_0019d248(&s), D_003F9260) == 0) {
        return FUN_00253db8(D_006C2D60[1].name);
    } else {
        char *o = FUN_00184158(FUN_0019d240(&s));

        if (o != 0) {
            return FUN_00253db8(o);
        }
        debug_print(4, D_003E1EA0, FUN_0019d240(&s));
        return FUN_00253db8(0);
    }
}
