/* Lê o texto dos grupos de sons aleatórios (tempo mínimo e máximo, volume e lista de nomes). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7FF4, 4");

typedef struct Name { char text[0x28]; s8 flag; } Name;     /* 0x29 */

typedef struct Group {
    s32 min;            /* 0x00 */
    s32 max;            /* 0x04 */
    s32 count;          /* 0x08 */
    s32 time;           /* 0x0C */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    Name name[16];      /* 0x18 */
} Group;                /* 0x2A8 */

extern s32 D_003F7FF4;
extern Group D_0069B340[16];
extern u8 D_003F5A81[];
extern struct { u32 seed; } D_003F7278;
extern char D_003F7FF8[];
extern char D_003F8000[];
extern char D_003F8008[];
extern char D_003F8010[];

extern char *FUN_001a4b10(char *text, char *token);
extern void *lib_memset(void *, s32, s32);
extern char *lib_strchr(char *, s32);
extern s32 lib_sscanf(const char *, const char *, ...);
extern s32 lib_strstr(const char *, const char *);

static inline s32 low(s32 c)
{
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

static inline f32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * (1.0f / 65536.0f);
}

void FUN_001a4ee0(char *text)
{
    char token[0xA0];
    s32 lo, hi, v;
    s32 have;
    s32 n, second, named;
    char *p;

    D_003F7FF4 = 0;
    if (text == 0)
        return;
    lib_memset(D_0069B340, 0, sizeof(D_0069B340));
    if (*text == 0)
        return;
    have = 0;
    p = text;
    do {
        *p = low(*p);
        p++;
    } while (*p);
    while (*text) {
        if (!have)
            text = FUN_001a4b10(text, token);
        have = 0;
        if (token[0] == ';')
            continue;
        if (lib_strchr(token, '-')) {
            if (lib_sscanf(token, D_003F7FF8, &lo, &hi) != 2)
                continue;
        } else {
            if (lib_sscanf(token, D_003F8000, &lo) != 1)
                continue;
            hi = lo;
        }
        D_0069B340[D_003F7FF4].min = lo;
        D_0069B340[D_003F7FF4].max = hi;
        D_0069B340[D_003F7FF4].time =
            (D_0069B340[D_003F7FF4].min + rnd() * (D_0069B340[D_003F7FF4].max - D_0069B340[D_003F7FF4].min)) * 60.0f;
        n = 0;
        second = 0;
        named = 0;
        for (;;) {
            do {
                text = FUN_001a4b10(text, token);
            } while (token[0] == ';');
            if (!named && lib_sscanf(token, D_003F8000, &v) == 1) {
                if (!second) {
                    D_0069B340[D_003F7FF4].f10 = v;
                    second = 1;
                } else {
                    D_0069B340[D_003F7FF4].f14 = v;
                }
            } else if (lib_strstr(token, D_003F8008)) {
                lib_sscanf(token, D_003F8010, D_0069B340[D_003F7FF4].name[n].text);
                D_0069B340[D_003F7FF4].name[n].flag = 0;
                named = 1;
                n++;
            } else {
                break;
            }
        }
        have = 1;
        D_0069B340[D_003F7FF4].count = n;
        D_003F7FF4++;
    }
}
