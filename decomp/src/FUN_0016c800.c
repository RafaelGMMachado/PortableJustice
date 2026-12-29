/* FUN_0016c800 (casou 45/45): inicializa o estado de um objeto e dispara as animações/efeitos iniciais. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct {
    char pad0[0x534];
    s32 kind;          /* 0x534 */
    char pad538[0x64C - 0x538];
    void *table;       /* 0x64C */
    u8 f650;           /* 0x650 */
    char pad651[0x752 - 0x651];
    s16 f752;          /* 0x752 */
    char pad754[0xC04 - 0x754];
    s32 fC04;          /* 0xC04 */
    char padC08[0xD7C - 0xC08];
    s32 fD7C;          /* 0xD7C */
    char padD80[0xDE0 - 0xD80];
    s32 fDE0;          /* 0xDE0 */
    s32 fDE4;          /* 0xDE4 */
    s32 fDE8;          /* 0xDE8 */
} Obj;

extern void HUDMessage_construct(Obj *self);
extern void FUN_0016ba78(Obj *self, f32 t);
extern void FUN_0016b870(Obj *self, s32 a, s32 b, s32 c);
extern void FUN_0016da58(Obj *self, s32 a, s32 b, s32 c);
extern char D_003B64C8[];

Obj *HUDPauseMessage_construct(Obj *self) {
    HUDMessage_construct(self);
    self->table = D_003B64C8;
    self->fD7C = 0;
    self->fDE4 = 1;
    self->fDE8 = 1;
    self->f650 = 0;
    self->f752 = 0;
    if (self->kind == 2) {
        FUN_0016ba78(self, 5.0f);
    } else {
        FUN_0016ba78(self, -1.0f);
    }
    self->fC04 = 0;
    self->fDE0 = -1;
    FUN_0016b870(self, 0x43, 0x5B, 0x66);
    FUN_0016da58(self, 0x5F, 0x54, 0x26);
    return self;
}
