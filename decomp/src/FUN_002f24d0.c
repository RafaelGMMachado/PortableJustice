/* FUN_002f24d0: passo de um estado temporizado: antes do quadro 0x25 chama a animacao; depois,
 * quando termina, troca o som e encerra. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9BB8, 4");

typedef struct Self {
    char pad0[0x490];
    s32 frame;
    char pad494[0x70];
    s32 f504;
    char pad508[8];
    s32 limit;
    char pad514[0x64];
    s32 f578;
} Self;

extern char D_003E89A8[];
extern char D_003E8790[];
extern char *D_003F9BB8;

extern void FUN_002cae10(Self *, char *);
extern void FUN_002caaf0(Self *, s32);
extern void FUN_002f1d30(Self *);
extern f32 FUN_002ca018(Self *, s32);
extern void FUN_001a4038(s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Self *, f32);
extern void FUN_002cb4d0(Self *);
extern void FUN_002f19f8(Self *);

void FUN_002f24d0(Self *self) {
    s32 done;

    if (self->frame >= 0x25) {
        if (self->frame == 0x25) {
            FUN_002cae10(self, D_003E89A8);
        }
        done = 0;
        FUN_002f1d30(self);
        if (FUN_002ca018(self, 3) > 144.0f || self->frame > self->limit) {
            done = 1;
        }
        if (self->limit == 0x384 && self->f504 == 0) {
            done = 1;
        }
        if (done) {
            if (self->f578 != -1) {
                FUN_001a4038(self->f578);
            }
            FUN_001a43f8(lump_get_entry(D_003E8790, D_003F9BB8, 1), self, 1.0f);
            FUN_002cb4d0(self);
            FUN_002f19f8(self);
        }
    } else {
        FUN_002caaf0(self, 3);
    }
}
