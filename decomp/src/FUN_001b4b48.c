/* Reserva a memória da fase pela maior janela de 3x3 setores do mapa. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Ent {
    char *name;     /* 0x00 */
    char pad04[0x20];
    s32 flags;      /* 0x24 */
    char pad28[0x14];
} Ent;              /* 0x3C */

typedef struct World {
    s32 count;      /* 0x00 */
    char pad04[0x20];
    Ent *ents;      /* 0x24 */
    char pad28[0x38];
    s32 blocks;     /* 0x60 */
    char pad64[0x18];
    void *mem;      /* 0x7C */
} World;

extern char D_003F8570[];
extern char D_003D5BC0[];
extern char D_003D5BE8[];
extern char D_003D5C08[];
extern char D_003D5C38[];

extern s32 lib_sprintf(char *, const char *, ...);
extern void lump_get(char *);
extern void world_textures_load_permanent(void);
extern s32 FUN_001b4ae0(World *w, s32 x, s32 y);
extern s32 FUN_0017b418(void);
extern void debug_print(s32, const char *, ...);
extern void FUN_0017b3f0(void);
extern void *FUN_0017b478(s32, const char *);

void FUN_001b4b48(World *w)
{
    s32 i;

    for (i = 0; i < w->count; i++) {
        if (w->ents[i].flags & 0x800) {
            char buf[0xA0];

            lib_sprintf(buf, D_003F8570, w->ents[i].name);
            lump_get(buf);
        }
    }
    world_textures_load_permanent();
    if (w->blocks != 0 && w->mem == 0) {
        s32 bx = 0, by = 0, best = 0;
        s32 x, y;
        s32 avail;

        for (y = 1; y < 99; y++) {
            for (x = 1; x < 99; x++) {
                s32 n = FUN_001b4ae0(w, x - 1, y - 1) + FUN_001b4ae0(w, x - 1, y) + FUN_001b4ae0(w, x - 1, y + 1)
                      + FUN_001b4ae0(w, x, y - 1) + FUN_001b4ae0(w, x, y) + FUN_001b4ae0(w, x, y + 1)
                      + FUN_001b4ae0(w, x + 1, y - 1) + FUN_001b4ae0(w, x + 1, y) + FUN_001b4ae0(w, x + 1, y + 1);

                if (n > best) {
                    best = n;
                    bx = x;
                    by = y;
                }
            }
        }
        w->blocks = best;
        avail = FUN_0017b418();
        debug_print(2, D_003D5BC0, bx, by, best);
        debug_print(2, D_003D5BE8, w->blocks, (w->blocks << 17) >> 10);
        debug_print(2, D_003D5C08, avail);
        FUN_0017b3f0();
        w->mem = FUN_0017b478(w->blocks << 17, D_003D5C38);
    }
}
