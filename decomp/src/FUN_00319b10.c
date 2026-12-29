/* Abre o filme de audio `name` e avisa se falhar. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* Filme aberto (biblioteca Bink; nomes sao hipoteses). */
typedef struct Bink {
    s32 width;      /* 0x00 */
    s32 height;     /* 0x04 */
    u32 frames;     /* 0x08 */
    u32 frame;      /* 0x0C */
    u32 f10;
    u32 rate;       /* 0x14 */
    u32 f18;
    s32 error;      /* 0x1C */
} Bink;

extern Bink *D_003FBF1C;
extern char D_003F9E88[], D_003EBA30[], D_003EBA40[];
extern void BinkClose(Bink *);
extern s32 lib_sprintf(char *, const char *, ...);
extern char *lump_get_entry(const char *, const char *, s32);
extern Bink *FUN_00355fb0(const char *, u32);
extern char *FUN_00358bd0(void);
extern void debug_print(s32, const char *, ...);

void audio_movie_open(const char *name)
{
    char path[0x80];

    if (D_003FBF1C != 0)
        BinkClose(D_003FBF1C);
    lib_sprintf(path, D_003F9E88, name);
    D_003FBF1C = FUN_00355fb0(lump_get_entry(D_003EBA30, path, 1), 0x04000400);
    if (D_003FBF1C == 0)
        debug_print(2, D_003EBA40, path, FUN_00358bd0());
}
