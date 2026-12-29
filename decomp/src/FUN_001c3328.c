/* FUN_001c3328: mostra o texto de ajuda do jogador (se o 1o caractere for um botao, vira icone). Nomes e layout sao
 * hipoteses. */
#include "../include/common.h"

typedef struct VE { s16 d; s16 pad; void *f; } VE;
typedef struct Marker {
    char p000[0x52C];
    s32 id;                 /* 0x52C */
    char p530[0x11C];
    VE *vt;                 /* 0x64C */
} Marker;
typedef struct Self {
    char p000[0x368];
    s32 player;             /* 0x368 */
    char p36C[0x2C];
    s32 hintId;             /* 0x398 */
} Self;

extern s32 D_003FACF8[2];
extern char D_003F8810[] __attribute__((aligned(8))), D_003F8818[];
extern void *D_003F7AE0;
extern s32 FUN_00164d40(s32);
extern void FUN_00148630(char *, u16 *);
extern Marker *FUN_00171380(void *, s32);
extern Marker *FUN_0016ec38(char *, s32);
extern void FUN_0016b9f0(Marker *, s32);
extern void FUN_0016ba78(Marker *, f32);
extern void FUN_0016ba80(Marker *, s32);
extern void FUN_0016ec30(Marker *, s32);

static inline void set_text(Marker *m, u16 *text)
{
    VE *e = &m->vt[9];

    ((void (*)(void *, u16 *))e->f)((char *)m + e->d, text);
}

Marker *FUN_001c3328(Self *self, u16 *text)
{
    char buf[0x100];
    s32 button = 0;
    Marker *m;

    if (text) {
        if (*text == FUN_00164d40(D_003FACF8[self->player]))
            button = D_003FACF8[self->player];
        else if (*text == FUN_00164d40(0x10))
            button = 0x10;
        if (button)
            FUN_00148630(buf, text + 1);
        else
            FUN_00148630(buf, text);
    } else {
        __builtin_memcpy(buf, D_003F8810, 5);
    }
    m = FUN_00171380(D_003F7AE0, self->hintId);
    if (!m) {
        m = FUN_0016ec38(D_003F8818, self->player == 1);
        FUN_0016b9f0(m, 30);
        FUN_0016ba78(m, -1.0f);
        self->hintId = m->id;
    }
    if (text) {
        if (button) {
            FUN_0016ec30(m, button);
            set_text(m, text + 1);
        } else {
            set_text(m, text);
        }
        FUN_0016ba78(m, -1.0f);
        FUN_0016ba80(m, 1);
    } else {
        FUN_0016ba78(m, 2.0f);
        FUN_0016ba80(m, 0);
    }
    return m;
}
