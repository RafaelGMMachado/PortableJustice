/* FUN_00177760: enfileira um icone de botao com texto na posicao dada (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct Item {
    V2 pos;                     /* 0x00 */
    s32 image;                  /* 0x08 */
    s32 id;                     /* 0x0C */
    f32 scale;                  /* 0x10 */
    s32 a;                      /* 0x14 */
    s32 b;                      /* 0x18 */
} Item;

extern Item D_005B6A80[];
extern s32 D_003FAE18;
extern char D_003F7C18[];
extern char D_003F7C20[];
extern char D_003F7C28[];
extern char D_003F7C30[];
extern char D_003F7C38[];
extern char D_003D06F8[];
extern char D_003D0708[];
extern char D_003D0718[];
extern char D_003D0728[] __attribute__((aligned(8)));
extern char D_003D0738[] __attribute__((aligned(8)));
extern char D_003D0748[] __attribute__((aligned(8)));
extern char D_003D0758[] __attribute__((aligned(8)));
extern char D_003D0768[];
extern char D_003D07A8[];
extern char D_003D07D0[];

extern void lib_sscanf(const char *s, const char *fmt, ...);
extern s32 lib_strncmp(const char *a, const char *b, s32 n);
extern s32 lib_strcmp(const char *a, const char *b);
extern void lib_sprintf(char *out, const char *fmt, ...);
extern f64 lib_fptodp(f32 v);
extern void debug_print(s32 level, const char *fmt, ...);
extern s32 lump_get_entry(const char *dir, const char *name, s32 flag);

void FUN_00177760(V2 *pos, s32 id, const char *name, s32 angle, const char *offset, const char *small, s32 a,
                  s32 b)
{
    char buf[0x100];
    f32 dx = 0.0f;
    f32 dy = 0.0f;
    s32 isSmall = 0;
    s32 n;

    if (name == 0)
        return;
    if (offset != 0)
        lib_sscanf(offset, D_003F7C18, &dx, &dy);
    if (small != 0)
        lib_sscanf(small, D_003F7C20, &isSmall);
    if (lib_strncmp(name, D_003F7C28, 4) == 0) {
        n = -1;
        if (lib_strcmp(name, D_003F7C30) == 0)
            n = 0;
        else if (lib_strcmp(name, D_003D06F8) == 0)
            n = 1;
        else if (lib_strcmp(name, D_003D0708) == 0)
            n = 2;
        else if (lib_strcmp(name, D_003D0718) == 0)
            n = 3;
        n -= angle / 0x4000;
        n += 4;
        n %= 4;
        switch (n) {
        case 0:
            __builtin_memcpy(buf, D_003D0728, 11);
            break;
        case 1:
            __builtin_memcpy(buf, D_003D0738, 13);
            break;
        case 2:
            __builtin_memcpy(buf, D_003D0748, 13);
            break;
        case 3:
            __builtin_memcpy(buf, D_003D0758, 13);
            break;
        }
    } else {
        lib_sprintf(buf, D_003F7C38, name);
    }
    D_005B6A80[D_003FAE18].pos.x = pos->x;
    D_005B6A80[D_003FAE18].pos.y = pos->y;
    D_005B6A80[D_003FAE18].pos.x += dx;
    D_005B6A80[D_003FAE18].pos.y += dy;
    debug_print(2, D_003D0768, name, D_003FAE18, angle, lib_fptodp(D_005B6A80[D_003FAE18].pos.x),
                 lib_fptodp(D_005B6A80[D_003FAE18].pos.y));
    debug_print(2, D_003D07A8, buf);
    D_005B6A80[D_003FAE18].image = lump_get_entry(D_003D07D0, buf, 1);
    D_005B6A80[D_003FAE18].id = id;
    D_005B6A80[D_003FAE18].scale = isSmall ? 0.65f : 1.0f;
    D_005B6A80[D_003FAE18].a = a;
    D_005B6A80[D_003FAE18].b = b;
    D_003FAE18++;
}
