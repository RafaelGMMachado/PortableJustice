#include "../include/function_names.h"
#include "../include/common.h"

/* Resposta de um comando do cartao de memoria (libmc). Nomes sao hipoteses. */
typedef struct Cmd { s32 id; s32 a; s32 b; } Cmd;
typedef struct Time { u8 f0; u8 sec; u8 min; u8 hour; u8 month; u8 day; u16 year; } Time;
typedef struct DirEntry { Time create; Time modify; s32 size; u16 attr; char p16[10]; char name[0x20]; } DirEntry;

extern s32 D_003FAEB4; /* resultado */
extern struct { s32 v; } D_003FAEC0; /* arquivo aberto */
extern s32 D_003FAEC4; /* entradas lidas */
extern s32 D_003FAEC8;
extern s32 D_003FAECC;
extern s32 D_003FAED8; /* tipo do cartao */
extern s32 D_003FAEDC; /* descritor */
extern DirEntry D_005CDB80[];
extern s32 D_005CDF80[][2]; /* formatado */
extern s32 D_005CDF90[][2]; /* presente */
extern s32 D_005CDFA0[][2]; /* trocado */

extern const char D_003D0B18[], D_003D0B38[], D_003D0B58[], D_003D0B78[], D_003D0BA8[], D_003D0BC0[], D_003D0BD8[];
extern const char D_003D0BF8[], D_003D0C18[], D_003D0C38[], D_003D0C78[], D_003D0C98[], D_003D0CD8[], D_003D0CF8[];
extern const char D_003D0D38[], D_003D0D70[], D_003D0DB0[], D_003D0DC8[], D_003D0DD8[], D_003D0DF8[], D_003D0E28[];
extern const char D_003D0E60[], D_003D0E80[], D_003D0EB0[], D_003D0EE0[], D_003D0F00[], D_003D0F20[], D_003D0F40[];
extern const char D_003D0F60[], D_003D0F80[];

extern void debug_print(s32 type, const char *msg, ...);
extern void FUN_0017a8f0(Time *t);
extern s32 FUN_0034b630(s32 port);
extern void FUN_0034d298(s32 fd);
extern void sceMcSync(s32 a, s32 b, s32 c);

void FUN_0017aac0(Cmd *cmd, s32 *out)
{
    s32 i;

    switch (cmd->id) {
    case 0:
        if (D_003FAEB4 == 0)
            return;
        D_003FAEC0.v = 0;
        debug_print(0x8000, D_003D0B18, cmd->a);
        switch (D_003FAEB4) {
        case -2:
            debug_print(0x8000, D_003D0B38);
            goto done;
        case -3:
            debug_print(0x8000, D_003D0B58);
            goto done;
        case -4:
            debug_print(0x8000, D_003D0B78);
            return;
        case -5:
            debug_print(0x8000, D_003D0BA8);
            return;
        case -7:
            debug_print(0x8000, D_003D0BC0);
            goto done;
        default:
            debug_print(0x8000, D_003D0BD8, D_003FAEB4);
            goto done;
        }
    case 1:
        if (D_003FAEB4 == 0)
            return;
        debug_print(0x8000, D_003D0BF8);
        goto fail;
    case 5:
        if (D_003FAEB4 == cmd->b)
            return;
        debug_print(0x8000, D_003D0C18);
        debug_print(0x8000, D_003D0C38, cmd->b, D_003FAEB4);
        goto done;
    case 3:
    case 4:
        if (cmd->id == 3) {
            if (D_003FAEB4 != cmd->b) {
                debug_print(0x8000, D_003D0C78);
                debug_print(0x8000, D_003D0C98, cmd->b, D_003FAEB4);
                D_003FAEB4 = -50;
                goto done;
            }
        }
        if (D_003FAEB4 >= 0)
            return;
        debug_print(0x8000, D_003D0C78);
        goto fail;
    case 2:
        if (D_003FAEB4 >= 0)
            return;
        debug_print(0x8000, D_003D0CD8);
        goto fail;
    case 9:
        if (D_003FAEB4 < 0)
            debug_print(0x8000, D_003D0CF8);
        if (D_003FAEB4 == 0) {
            debug_print(0x8000, D_003D0D38, cmd->a, cmd->b);
            D_005CDF80[cmd->a][cmd->b] = 1;
        }
        return;
    case 10:
        if (D_003FAEB4 < 0)
            debug_print(0x8000, D_003D0D70);
        return;
    case 6:
        if (D_003FAEB4 < 0) {
            debug_print(0x8000, D_003D0DB0);
            goto fail;
        }
        D_003FAEC4 = D_003FAEB4;
        for (i = 0; i < D_003FAEC4; i++) {
            DirEntry *e;

            FUN_0017a8f0(&D_005CDB80[i].modify);
            e = &D_005CDB80[i];
            FUN_0017a8f0(&e->create);
            debug_print(0x8000, D_003D0DC8, i, D_005CDB80[i].name, e->size);
        }
        return;
    case 7:
        if (D_003FAEB4 >= 0)
            return;
        debug_print(0x8000, D_003D0DD8);
        goto fail;
    case 8:
        debug_print(0x8000, D_003D0DF8, cmd->a, cmd->b, D_003FAEB4, D_003FAED8);
        D_005CDF90[cmd->a][cmd->b] = 0;
        D_005CDFA0[cmd->a][cmd->b] = 0;
        if (D_003FAEB4 == -1 || D_003FAEB4 == -2)
            D_005CDFA0[cmd->a][cmd->b] = 1;
        if (D_003FAED8 == 2) {
            if (cmd->b >= FUN_0034b630(cmd->a))
                D_003FAEB4 = -10;
            else if (D_003FAEB4 == -1)
                D_005CDF80[cmd->a][cmd->b] = 1;
            else if (D_003FAEB4 == -2)
                D_005CDF80[cmd->a][cmd->b] = 0;
            if (D_003FAEB4 > -10)
                D_005CDF90[cmd->a][cmd->b] = 1;
        } else
            D_003FAEB4 = -10;
        if (D_005CDF90[cmd->a][cmd->b] == 0)
            D_005CDF80[cmd->a][cmd->b] = 0;
        debug_print(0x8000, D_003D0E28, cmd->a, cmd->b, D_005CDF90[cmd->a][cmd->b], D_005CDF80[cmd->a][cmd->b],
                     D_005CDFA0[cmd->a][cmd->b]);
        return;
    case 11:
        if (D_003FAEB4 >= 0)
            return;
        debug_print(0x8000, D_003D0E60);
        goto done;
    case 13:
        D_003FAEC8 = D_003FAECC;
        if (D_003FAEC0.v != 0) {
            D_003FAEC0.v = 0;
            FUN_0034d298(D_003FAEDC);
        }
        D_003FAEB4 = cmd->a;
        break;
    case 12:
        return;
    default:
        debug_print(0x8000, D_003D0E80);
        return;
    }
done:
    *out = D_003FAEB4;
    D_003FAEC8 = D_003FAECC;
    if (D_003FAEC0.v != 0) {
        debug_print(0x8000, D_003D0EB0);
        D_003FAEC0.v = 0;
        FUN_0034d298(D_003FAEDC);
        sceMcSync(0, 0, 0);
    }
    return;
fail:
    if (D_003FAEB4 < -9) {
        debug_print(0x8000, D_003D0EE0);
        goto done;
    }
    switch (D_003FAEB4) {
    case -1:
        debug_print(0x8000, D_003D0F00);
        return;
    case -2:
        debug_print(0x8000, D_003D0F20);
        return;
    case -3:
        debug_print(0x8000, D_003D0F40);
        goto done;
    case -4:
        debug_print(0x8000, D_003D0F60);
        return;
    default:
        debug_print(0x8000, D_003D0F80, D_003FAEB4);
        return;
    }
}
