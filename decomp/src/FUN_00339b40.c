/* FUN_00339b40: comandos que o menu em Flash manda para o jogo, terceira parte (nome, argumentos, numero).
 * Irma da FUN_00338800 e da FUN_00339ff0. Nomes de campos e funcoes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Text { u8 p0[0x80]; s64 f80; s64 f88; } Text;

extern s32 lib_strcmp(char *, char *);
extern char *lib_strcat(char *, char *);
extern void debug_print(s32, char *, ...);
extern void flash_set_variable(void *, char *, char *, s32);
extern void FUN_00335400(void *, s32 *, s32, char *);
extern Text *FUN_00331da0(void *, char *, s32);
extern s32 card_command(s32, s32, s32);
extern s32 FUN_00330d60(void);
extern s32 FUN_001c0338(s32, u8);
extern s32 FUN_0019be28(void);
extern void FUN_00119820(void);
extern void FUN_0019a178(s32, s32);
extern s32 FUN_0019a250(void);
extern void FUN_00110350(void);
extern char *FUN_00110580(void);

extern char D_003EEC48[], D_003EEC58[], D_003EEC68[], D_003EEC78[], D_003EEC88[], D_003EECA0[], D_003EECB0[];
extern char D_003EECC0[], D_003EECD0[], D_003EECE0[], D_003EECF0[], D_003EED00[], D_003EED10[], D_003EED20[];
extern char D_003EED38[], D_003EED48[], D_003EED60[], D_003EED70[], D_003EED80[], D_003EE3A0[];
extern char D_003EE388[] __attribute__((aligned(8)));
extern char D_003FA730[], D_003FA738[], D_003FA740[], D_003FA748[], D_003FA750[], D_003FA350[], D_003FA360[];
extern char D_003FA3D8[], D_003FA408[], D_003FA4D0[];
extern struct { u8 p[0x3C]; s32 f3C; } D_004C2200; /* a mesma lista da FUN_001183e8 */
extern s32 D_003F75C4, D_003F7604, D_003FABF0, D_003FA1A8;
extern s32 D_003FA214, D_003FA228, D_003FA234, D_003FA238, D_003FA248;

/* variaveis deste arquivo no original: acesso por gp */
#ifdef __mips__
__asm__(".extern D_003F7604, 4");
__asm__(".extern D_003FA214, 4");
__asm__(".extern D_003FA228, 4");
__asm__(".extern D_003FA234, 4");
__asm__(".extern D_003FA238, 4");
__asm__(".extern D_003FA248, 4");
#endif

#define IS(s) (!FUN_00374f74(cmd, s))
#define SET(name, value) FUN_00333fb0(movie, name, value, 0)
#define BOOL(x) ((x) ? D_003FA360 : D_003FA350)
#define LOG 0x40000

void flash_command_menu3(void *movie, char *cmd, char *args, s32 n)
{
    char buf[32];
    s32 v[2];
    s32 w[3];

    if (IS(D_003EEC48)) {
        Text *o = FUN_00331da0(movie, args, 0);

        if (o)
            o->f88 = 0xFFD9B500;
    } else if (IS(D_003EEC58)) {
        FUN_00335400(movie, v, 2, args);
        D_003FABF0 = v[0] + 1;
        D_003F7604 = v[1] + 1;
    } else if (IS(D_003FA730)) {
        SET(D_003FA738, BOOL(card_command(0x14, 0, 0)));
    } else if (IS(D_003EEC68)) {
        SET(D_003EEC78, BOOL(FUN_00330d60()));
    } else if (IS(D_003EEC88)) {
        FUN_00335400(movie, w, 3, args);
        if (w[0] == 0)
            SET(D_003EECA0, BOOL(FUN_001c0338(w[1], w[2])));
        else
            SET(D_003EECB0, BOOL(FUN_001c0338(w[1], w[2])));
    } else if (IS(D_003EECC0)) {
        SET(D_003EECD0, BOOL(D_004C2200.f3C));
    } else if (IS(D_003EECE0)) {
        SET(D_003FA740, D_003FA350);
    } else if (IS(D_003EECF0)) {
        if (FUN_0019be28()) {
            SET(D_003FA4D0, D_003FA360);
            FUN_00119820();
        } else {
            SET(D_003FA4D0, D_003FA350);
        }
    } else if (IS(D_003EED00)) {
        SET(D_003FA408, BOOL(D_003FA1A8));
    } else if (IS(D_003EED10)) {
        debug_print(LOG, D_003EED20, n);
        D_003FA234 = 1;
        D_003FA214 = 0;
        D_003FA238 = 0;
        D_003FA248 = 0;
        D_003FA228 = n;
        FUN_0019a178(n, 0);
    } else if (IS(D_003EED38)) {
        debug_print(LOG, D_003EED20, n);
        D_003FA214 = 1;
        D_003F75C4 = 1;
        D_003FA234 = 1;
        D_003FA238 = 0;
        D_003FA248 = 0;
        D_003FA228 = n;
        FUN_0019a178(n, 1);
    } else if (IS(D_003FA748)) {
        s32 k = FUN_0019a250();

        debug_print(LOG, D_003EED48, k);
        SET(D_003FA750, BOOL(k));
    } else if (IS(D_003EED60)) {
        SET(D_003EED70, D_003FA238 ? D_003FA350 : D_003FA360);
    } else if (IS(D_003EED80)) {
        char *s;

        FUN_00110350();
        s = FUN_00110580();
        if (*s) {
            __builtin_memcpy(buf, D_003EE388, 20);
            lib_strcat(buf, s);
            flash_set_variable(movie, D_003FA3D8, buf, 1);
        } else {
            flash_set_variable(movie, D_003FA3D8, D_003EE3A0, 1);
        }
    }
}
