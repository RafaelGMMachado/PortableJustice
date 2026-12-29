/* Le um comando "$nome(arg, "arg", ...)" de um texto de 16 bits. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct {
    s32 owner;       /* +0x00 */
    s32 pad04;
    u16 name[128];   /* +0x08 */
    u16 args[4][128];/* +0x108 */
    u8 count;        /* +0x508 */
} Command;

extern const char D_003D3F00[];

extern void FUN_001485d0(u16 *dst, u16 *src);
extern void FUN_00148600(u16 *dst, const char *src);

static inline s32 is_space(u16 c)
{
    switch (c) {
    case 9:
    case 10:
    case 13:
    case ' ':
        return 1;
    default:
        return 0;
    }
}

u16 *FUN_001a8080(void *self, s32 owner, u16 *s, Command *cmd)
{
    s32 i = 0;
    s32 n;

    if (*s != '$' || cmd == 0)
        return 0;
    s++;
    cmd->owner = owner;
    while (*s && !is_space(*s) && *s != '(')
        cmd->name[i++] = *s++;
    cmd->name[i] = 0;
    if (cmd->name[0] == '$') {
        FUN_001485d0(cmd->args[0], cmd->name + 1);
        cmd->count = 1;
        FUN_00148600(cmd->name, D_003D3F00);
        return s;
    }
    while (is_space(*s))
        s++;
    if (*s != '(')
        return 0;
    s++;
    n = 0;
    while (*s && *s != ')') {
        while (is_space(*s))
            s++;
        if (!*s)
            return 0;
        if (*s == '"') {
            s32 j = 0;
            u16 *d;

            s++;
            d = cmd->args[n];
            while (*s && *s != '"') {
                *d++ = *s++;
                if (++j == 128)
                    return 0;
            }
            if (!*s)
                return 0;
            *d = 0;
            while (*s && *s != ',' && *s != ')')
                s++;
            if (!*s)
                return 0;
            if (*s == ',')
                s++;
            n++;
        } else {
            s32 j = 0;
            u16 *d = cmd->args[n];

            while (*s && *s != ',' && *s != ')') {
                *d++ = *s++;
                if (++j == 128)
                    return 0;
            }
            if (!*s)
                return 0;
            if (j > 0) {
                do {
                    if (!is_space(cmd->args[n][j - 1]))
                        break;
                } while (--j > 0);
            }
            cmd->args[n][j] = 0;
            n++;
            if (*s == ',')
                s++;
        }
    }
    if (!*s)
        return 0;
    cmd->count = n;
    return s + 1;
}
