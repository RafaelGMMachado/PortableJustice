/* FUN_001b3728: construtor de objeto do cenário lido das propriedades do mapa (hipótese). */
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *vtbl;
    s16 type;  /* 0x04 */
    f32 f8;
} Self;

extern char D_003B7650[];
extern char D_003F84B0[];
extern char D_003F84B8[];
extern char D_003F84C0[];
extern char D_003D5898[];
extern char D_003D58A8[];
extern char D_003D58B8[];
extern char D_003D58C8[];
extern char D_003D58D8[];

extern void FUN_00188550(Self *, s32, V3, void *);
extern s64 FUN_00188fc8(Self *);
extern void FUN_00188fd0(Self *, s64);
extern char *FUN_001889d8(Self *, const char *, s32);
extern s32 FUN_00188b10(Self *, const char *, s32);
extern s32 FUN_00374f74(const char *, const char *);
extern void FUN_00177760(V3 *, s32, char *, s32, char *, char *, char *, char *);

Self *FUN_001b3728(Self *self, V3 pos, s32 type, void *env)
{
    char *s;

    FUN_00188550(self, 0, pos, env);
    self->type = type;
    self->vtbl = D_003B7650;
    FUN_00188fd0(self, FUN_00188fc8(self) | 0x08A00200);
    if (FUN_001889d8(self, D_003F84B0, 0) != 0) {
        self->f8 = (f32)FUN_00188b10(self, D_003F84B0, 0);
    }
    s = FUN_001889d8(self, D_003F84B8, 0);
    if (s != 0) {
        s32 flag = 0;
        char *a;
        char *b;
        char *c;
        char *d;

        if (FUN_00374f74(s, D_003F84C0) != 0) {
            flag = FUN_00374f74(s, D_003D5898) != 0;
        }
        a = FUN_001889d8(self, D_003D58A8, 0);
        b = FUN_001889d8(self, D_003D58B8, 0);
        c = FUN_001889d8(self, D_003D58C8, 0);
        d = FUN_001889d8(self, D_003D58D8, 0);
        FUN_00177760(&pos, flag, s, type, a, b, c, d);
    }
    return self;
}
