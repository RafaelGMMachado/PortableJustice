/* FUN_00338800: comandos que o menu em Flash manda para o jogo (nome, argumentos, numero).
 * Nomes de campos e funcoes sao hipoteses; os textos vem do binario. */
#include "../include/function_names.h"
#include "../include/common.h"

struct Pad { s32 f0; s32 f4; };
struct Slot { char name[0x10]; s8 empty; char p11[0x23]; };

extern s32 FUN_00110560(void);
extern s32 FUN_00110568(s32);
extern void FUN_00110320(s32, s32);
extern void FUN_00110600(s32, s32);
extern s32 FUN_00110760(s32);
extern s32 FUN_001198b0(void);
extern void FUN_00161cf0(void);
extern void FUN_001715b0(char *);
extern void FUN_00171798(char *);
extern struct Pad *pad_input(s32);
extern s32 FUN_0018a848(s32);
extern void FUN_0019a028(s32);
extern void FUN_0019a040(void);
extern void FUN_0019a078(void);
extern void FUN_0019a0a0(void);
extern void FUN_0019a0c8(void);
extern void FUN_0019a0f0(void);
extern void FUN_0019a1f8(s32);
extern void FUN_001abf10(s32, s32, s32, u8 *);
extern void FUN_001c02a8(s32, u8);
extern struct Pad *player_pad_input(s32);
extern s32 card_command(s32, s32 *, s32);
extern void FUN_003303e8(s32);
extern void FUN_00331e50(void *, char *, void *);
extern void flash_set_variable(void *, char *, char *, s32);
extern void FUN_00335400(void *, s32 *, s32, char *);
extern char *lib_strcat(char *, char *);
extern s32 lib_strcmp(char *, char *);
extern s32 lib_sprintf(char *, char *, ...);
extern s32 lib_strcasecmp(char *, char *);
extern void debug_print(s32, char *, ...);

extern char D_003EE708[], D_003EE718[], D_003EE728[], D_003EE738[], D_003EE748[], D_003EE758[], D_003EE768[];
extern char D_003EE778[], D_003EE788[], D_003EE798[], D_003EE7A8[], D_003EE7B8[], D_003EE7C8[], D_003EE7D8[];
extern char D_003EE7E8[], D_003EE7F8[], D_003EE808[], D_003EE820[], D_003EE838[], D_003EE848[], D_003EE858[];
extern char D_003EE868[], D_003EE878[], D_003EE888[], D_003EE8A8[], D_003EE8B8[], D_003EE8D8[], D_003EE8F0[];
extern char D_003EE908[], D_003EE918[], D_003EE928[], D_003EE938[], D_003EE960[], D_003EE978[], D_003EE998[];
extern char D_003EE9A8[], D_003EE9C0[], D_003EE9D0[], D_003EE9E0[], D_003EE9F0[], D_003EEA00[], D_003EEA18[];
extern char D_003EEA28[], D_003EEA50[], D_003EEA68[], D_003EEA78[], D_003EEA88[], D_003EEA98[], D_003EEAB0[];
extern char D_003EEAC0[], D_003EEAD8[], D_003EEAF0[], D_003EEB00[], D_003EEB10[], D_003EEB20[], D_003EEB38[];
extern char D_003EEB48[], D_003EEB58[], D_003EEB68[], D_003EEB80[], D_003EEB98[], D_003EEBA8[], D_003EEBC0[];
extern char D_003EEBD0[], D_003EEBE0[], D_003EEBF0[];
extern char D_003FA258[], D_003FA2A8[], D_003FA350[], D_003FA360[], D_003FA400[], D_003FA448[], D_003FA618[];
extern char D_003FA620[], D_003FA628[], D_003FA630[], D_003FA638[], D_003FA640[], D_003FA648[], D_003FA650[];
extern char D_003FA658[], D_003FA660[], D_003FA668[], D_003FA670[], D_003FA678[], D_003FA680[], D_003FA688[];
extern char D_003FA690[], D_003FA698[], D_003FA6A0[], D_003FA6A8[], D_003FA6B0[], D_003FA6B8[], D_003FA6C0[];
extern char D_003FA6C8[], D_003FA6D0[], D_003FA6D8[], D_003FA6E0[], D_003FA6E8[], D_003FA6F0[], D_003FA6F8[];
extern char D_003FA700[], D_003FA708[], D_003FA718[], D_003FA720[], D_003FA728[];
struct Boost { s32 a; u16 b; u8 c; };
extern struct Boost D_003FA710[]; /* "boost_" */
/* strcpy(d, "boost_") aberto em 4 + 2 + 1 bytes */
#define BOOSTCPY(d, q) { \
    d.a = (q)->a; \
    d.b = (q)->b; \
    d.c = (q)->c; \
}

extern char *D_003A6420[];
extern s8 D_003F798C;
extern s32 D_003F8058;
extern s32 D_003FA198;
extern s32 D_003FA1B0;
extern s32 D_003FA1B4;
extern s8 D_003FA218;
extern s32 D_003FA224;
extern s32 D_003FA228;
extern s32 D_003FA230;
extern s32 D_003FA23C;
extern s32 D_003FA240;
extern s32 D_003FA244;
extern s32 D_003FA248;
extern s8 D_003FA818;
extern s32 D_003FABF0;
extern s8 D_003FBF4A;
extern struct { s32 v; char p4[12]; } D_004C2238;
extern char D_00575CD0[], D_00575D50[];
extern s8 D_006D0552;
extern struct Slot D_006D05A0[];
extern char D_006D5650[];

/* variaveis deste arquivo no original: acesso por gp */
#ifdef __mips__
__asm__(".extern D_003F8058, 4");
__asm__(".extern D_003FA1B0, 4");
__asm__(".extern D_003FA218, 1");
__asm__(".extern D_003FA224, 4");
__asm__(".extern D_003FA228, 4");
__asm__(".extern D_003FA230, 4");
__asm__(".extern D_003FA23C, 4");
__asm__(".extern D_003FA240, 4");
__asm__(".extern D_003FA244, 4");
__asm__(".extern D_003FA248, 4");
#endif

#define IS(s) (!FUN_00374f74(cmd, s))
#define ARG(s) (!FUN_00374f74(args, s))
#define SET(name, value) FUN_00333fb0(movie, name, value, 0)
#define MSG(name, value) FUN_00331e50(movie, name, value)
#define LOG 0x40000

/* buffers de texto e numeros lidos dos argumentos */
struct Locals {
    s32 v[4];               /* 0x00 */
    union { char s[16]; struct Boost w; } b10;
    char b20[16];
    char b30[16];
    char b40[16];
};

void flash_command_menu(void *movie, char *cmd, char *args, s32 n)
{
    struct Locals l;

    if (IS(D_003EE708)) {
        lib_sprintf(l.b10.s, D_003FA258, D_003F798C);
        if (D_003F798C) {
            if (!D_003FA218) {
                D_003FA218 = 1;
                if (D_003FA1B4)
                    D_004C2238.v = 0;
                lib_sprintf(l.b10.s, D_003FA258, D_003FA230 + 1);
                SET(D_003EE718, l.b10.s);
                SET(D_003FA618, D_003FA360);
                MSG(D_003FA620, D_00575CD0);
                MSG(D_003FA628, D_00575D50);
            }
            if (player_pad_input(D_003FA230)->f4 && D_003FA218 == 1)
                SET(D_003FA630, D_003FA360);
        }
    } else if (IS(D_003EE728)) {
        if (!D_003FA218 && !pad_input(0)->f4) {
            D_003FA218 = 1;
            SET(D_003FA618, D_003FA360);
        }
        if (D_003FA218 == 1) {
            if (pad_input(0)->f4)
                SET(D_003FA630, D_003FA360);
            else
                SET(D_003FA630, D_003FA350);
        }
    } else if (IS(D_003EE738)) {
        if (D_003F798C) {
            if (!D_003FA218) {
                D_003FA218 = 1;
                SET(D_003FA618, D_003FA360);
                lib_sprintf(l.b20, D_003FA258, D_003FA230 + 1);
                SET(D_003EE718, l.b20);
                if (D_003FABF0 == 2) {
                    if (D_003FA230) {
                        MSG(D_003FA638, D_00575CD0);
                        MSG(D_003FA640, D_00575D50);
                    } else {
                        MSG(D_003FA620, D_00575CD0);
                        MSG(D_003FA628, D_00575D50);
                    }
                } else if (n == 2) {
                    MSG(D_003FA620, D_00575CD0);
                    MSG(D_003FA628, D_00575D50);
                } else {
                    MSG(D_003FA638, D_00575CD0);
                    MSG(D_003FA640, D_00575D50);
                }
            }
            if (D_003FA218 == 1) {
                if (player_pad_input(D_003FA230)->f4)
                    SET(D_003FA630, D_003FA360);
                else
                    SET(D_003FA630, D_003FA350);
            }
        }
    } else if (IS(D_003EE748)) {
        FUN_00161cf0();
    } else if (IS(D_003EE758)) {
        if (D_003FA198 == 1 && D_003FA224 != -1)
            SET(D_003EE768, D_003FA360);
        else if (D_003FA198 == 2)
            SET(D_003EE768, D_003FA400);
        else if (D_003FA198 == 3 && D_003FA224 != -1)
            SET(D_003EE768, D_003FA648);
        else
            SET(D_003EE768, D_003FA350);
    } else if (IS(D_003EE778)) {
        FUN_00335400(movie, l.v, 4, args);
        l.b10.s[0] = l.v[3] / 10 + 1;
        l.b10.s[1] = l.v[3] % 10;
        FUN_001abf10(l.v[0], l.v[1] - 1, l.v[2] - 1, (u8 *)l.b10.s);
    } else if (IS(D_003EE788)) {
        s32 i;

        for (i = 0; i < n; i++)
            FUN_00171798(D_003EE798);
    } else if (IS(D_003EE7A8)) {
        FUN_00335400(movie, l.v, 2, args);
        FUN_001c02a8(l.v[0], l.v[1]);
    } else if (IS(D_003EE7B8)) {
        u8 half;

        FUN_00335400(movie, l.v, 2, args);
        half = FUN_00110560() >> 1;
        if ((u8)FUN_00110568(l.v[0]) < half)
            FUN_00110600(l.v[0], l.v[1]);
    } else if (IS(D_003EE7C8)) {
        s32 k = FUN_00110760(n);

        if (k != -1) {
            lib_sprintf(l.b10.s, D_003FA258, k);
            if (D_003FABF0 == 1) {
                SET(D_003EE7D8, l.b10.s);
            } else {
                lib_sprintf(l.b30, D_003EE7E8, n);
                SET(l.b30, l.b10.s);
            }
        }
    } else if (IS(D_003EE7F8)) {
        FUN_00335400(movie, l.v, 2, args);
        FUN_00110320(l.v[0], l.v[1]);
    } else if (IS(D_003EE808)) {
        debug_print(LOG, D_003EE820, n);
        if (n < 6) {
            D_003FA224 = n;
            FUN_0019a028(n);
        } else {
            D_003FA224 = -1;
            FUN_0019a028(-1);
        }
    } else if (IS(D_003EE838)) {
        debug_print(LOG, D_003EE848);
        FUN_0019a040();
    } else if (IS(D_003EE858)) {
        debug_print(LOG, D_003EE868);
        if (D_003FBF4A) {
            debug_print(LOG, D_003EE878);
            if (D_006D0552) {
                debug_print(LOG, D_003EE888);
                SET(D_003EE8A8, D_003FA360);
            } else {
                debug_print(LOG, D_003EE8B8);
                SET(D_003EE8A8, D_003FA350);
                if (ARG(D_003FA650)) {
                    SET(D_003FA658, D_003FA660);
                    SET(D_003FA668, D_003FA670);
                    SET(D_003FA678, D_003FA680);
                } else {
                    SET(D_003FA658, D_003FA670);
                }
            }
        } else {
            debug_print(LOG, D_003EE8D8);
        }
    } else if (IS(D_003FA688)) {
        debug_print(LOG, D_003FA690);
        card_command(0x11, 0, 0);
    } else if (IS(D_003EE8F0)) {
        if (card_command(0x14, 0, 0)) {
            SET(D_003EE908, D_003FA350);
            SET(D_003EE918, D_003FA350);
        } else {
            s32 err = card_command(0x17, 0, 0);

            if (D_003FA248) {
                err = D_003FA248;
                D_003FA248 = 0;
            }
            debug_print(LOG, D_003EE928, err);
            if (!err) {
                SET(D_003EE908, D_003FA360);
                SET(D_003EE918, D_003FA350);
            } else {
                lib_sprintf(l.b10.s, D_003FA258, err);
                SET(D_003FA698, l.b10.s);
                SET(D_003EE908, D_003FA350);
                SET(D_003EE918, D_003FA360);
                SET(D_003FA658, D_003FA660);
                SET(D_003FA6A0, D_003FA660);
                switch (err) {
                case 1:
                case 2:
                case 3:
                    if (ARG(D_003FA650)) {
                        if (D_003FA198 > 0) {
                            SET(D_003FA668, D_003FA6A8);
                            SET(D_003FA678, D_003FA6B0);
                        } else {
                            SET(D_003FA668, D_003FA6A8);
                            SET(D_003FA678, D_003FA680);
                        }
                    } else if (ARG(D_003FA6B8)) {
                        SET(D_003FA668, D_003FA6A8);
                        SET(D_003FA678, D_003FA6C0);
                    } else {
                        SET(D_003FA658, D_003FA6A8);
                    }
                    break;
                case 4:
                    SET(D_003FA668, D_003FA670);
                    break;
                case 5:
                    SET(D_003FA658, D_003EE938);
                    break;
                case 6:
                    SET(D_003FA658, D_003EE960);
                    break;
                case 7:
                    if (!D_003FA818) {
                        SET(D_003FA658, D_003FA6C8);
                    } else {
                        SET(D_003FA668, D_003FA6C8);
                        SET(D_003FA678, D_003FA680);
                    }
                    break;
                case 8:
                    SET(D_003FA658, D_003FA6D0);
                    break;
                case 9:
                    SET(D_003FA658, D_003FA6D8);
                    break;
                case 10:
                    debug_print(LOG, D_003EE978);
                    SET(D_003FA658, D_003FA6E0);
                    break;
                case 11:
                    D_003FA240 = card_command(9, 0, 0);
                    if (!D_003FA818) {
                        SET(D_003FA668, D_003FA6E8);
                        SET(D_003FA678, D_003FA2A8);
                        SET(D_003FA6A0, D_003FA680);
                    } else {
                        SET(D_003FA668, D_003FA6E8);
                        SET(D_003FA6A0, D_003FA680);
                    }
                    break;
                case 12:
                    if (ARG(D_003FA6B8)) {
                        SET(D_003FA658, D_003FA6F0);
                    } else if (!D_003FA818) {
                        SET(D_003FA668, D_003FA6F0);
                        SET(D_003FA678, D_003FA6F8);
                    } else {
                        SET(D_003FA668, D_003FA6F0);
                        SET(D_003FA6A0, D_003FA6F8);
                    }
                    break;
                case 13:
                    SET(D_003FA658, D_003FA700);
                    break;
                default:
                    SET(D_003FA658, D_003FA708);
                    break;
                }
            }
        }
    } else if (IS(D_003EE998)) {
        debug_print(LOG, D_003EE9A8, D_003FA23C);
        lib_sprintf(l.b10.s, D_003FA258, D_003FA23C);
        SET(D_003EE9C0, l.b10.s);
    } else if (IS(D_003EE9D0)) {
        debug_print(LOG, D_003EE9E0);
        FUN_0019a078();
    } else if (IS(D_003EE9F0)) {
        debug_print(LOG, D_003EEA00);
        card_command(7, &D_003FA23C, 0);
    } else if (IS(D_003EEA18)) {
        card_command(8, &D_003FA244, 0);
        debug_print(LOG, D_003EEA28, D_003FA244);
    } else if (IS(D_003EEA50)) {
        s32 empty = 0;
        s32 corrupt = 0;
        s32 i;

        for (i = 0; i < 6; i++) {
            struct Slot *p = &D_006D05A0[i];

            if (p->empty)
                empty++;
            else if (p->name[0] && !lib_strcasecmp(p->name, D_003FA448))
                corrupt++;
        }
        lib_sprintf(l.b10.s, D_003FA258, empty);
        SET(D_003EEA68, l.b10.s);
        lib_sprintf(l.b10.s, D_003FA258, corrupt);
        SET(D_003EEA78, l.b10.s);
    } else if (IS(D_003EEA88)) {
        /* valem para o laco e para o quarto bonus: declaradas fora dos dois */
        s32 i;
        s32 name, level;

        FUN_00335400(movie, l.v, 4, args);
        for (i = 0; i < 3; i++) {
            name = l.v[i] / 10;
            level = l.v[i] % 10;
            name++;
            BOOSTCPY(l.b10.w, D_003FA710);
            lib_strcat(l.b10.s, D_003A6420[name]);
            lib_sprintf(l.b40, D_003FA258, level);
            lib_strcat(l.b10.s, l.b40);
            FUN_00171798(l.b10.s);
        }
        name = l.v[3] / 10;
        level = l.v[3] % 10;
        name++;
        BOOSTCPY(l.b10.w, D_003FA710);
        lib_strcat(l.b10.s, D_003A6420[name]);
        lib_sprintf(l.b40, D_003FA258, level);
        lib_strcat(l.b10.s, l.b40);
        FUN_001715b0(l.b10.s);
    } else if (IS(D_003EEA98)) {
        if (FUN_0018a848(n)) {
            if (n == 1)
                SET(D_003EEAB0, D_003FA360);
            else
                SET(D_003FA718, D_003FA360);
        } else {
            if (n == 1)
                SET(D_003EEAB0, D_003FA350);
            else
                SET(D_003FA718, D_003FA350);
        }
    } else if (IS(D_003EEAC0)) {
        debug_print(LOG, D_003EEAD8);
        FUN_0019a0a0();
    } else if (IS(D_003EEAF0)) {
        debug_print(LOG, D_003EEB00);
        FUN_0019a0c8();
    } else if (IS(D_003EEB10)) {
        debug_print(LOG, D_003EEB20);
        FUN_0019a0f0();
    } else if (IS(D_003EEB38)) {
        s32 count = FUN_001198b0();

        lib_sprintf(D_006D5650, D_003FA258, count);
        SET(D_003FA720, D_006D5650);
    } else if (IS(D_003EEB48)) {
        if (n)
            D_003F8058 = 1;
        else
            D_003F8058 = 0;
    } else if (IS(D_003EEB58)) {
        debug_print(LOG, D_003EEB68, n);
        if (n >= 0)
            FUN_0019a1f8(n);
    } else if (IS(D_003EEB80)) {
        if (card_command(0x14, 0, 0))
            SET(D_003EEB98, D_003FA350);
        else
            SET(D_003EEB98, D_003FA360);
    } else if (IS(D_003EEBA8)) {
        D_003F798C = 0;
        D_003FA218 = 0;
        if (D_003FA1B4)
            D_004C2238.v = 1;
    } else if (IS(D_003FA728)) {
        FUN_003303e8(-1);
    } else if (IS(D_003EEBC0)) {
        D_003FA1B0 = 1;
        D_003FABF0 = 1;
        FUN_003303e8(-1);
    } else if (IS(D_003EEBD0)) {
        FUN_003303e8(-1);
    } else if (IS(D_003EEBE0)) {
        debug_print(LOG, D_003EEBF0, n);
        D_003FA228 = n;
    }
}
