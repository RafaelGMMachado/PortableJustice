/* Método de 3 estados (+0x4B0): aviso, início do fluxo e leitura de um registro de dois u16. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad000[0x2C];
    /* 0x02C */ u8 *data;
    /* 0x030 */ s64 pos;
    char pad038[0x490 - 0x38];
    /* 0x490 */ u8 *cur;
    char pad494[0x4A8 - 0x494];
    /* 0x4A8 */ s64 f4A8;
    /* 0x4B0 */ s32 state;
    char pad4B4[4];
    /* 0x4B8 */ s32 f4B8;
    /* 0x4BC */ s32 f4BC;
    /* 0x4C0 */ s32 f4C0;
} Obj;

extern char D_006D5650[];
extern char D_003ECFB0[];
extern char D_003ECFD0[];

extern void lib_sprintf(char *out, char *fmt, ...);
extern void FUN_0032dc08(Obj *self, s64 n, s32 stereo, s32 is16, void *out);
extern void FUN_0032aea8(Obj *self);
extern void FUN_0032da58(Obj *self, s32 v);

static inline s32 rd16(Obj *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 2;
    return p[0] | (p[1] << 8);
}

void FUN_0032e3c8(Obj *self)
{
    switch (self->state) {
    case 0:
        lib_sprintf(D_006D5650, D_003ECFB0);
        break;
    case 1:
        self->f4A8 = 0;
        self->cur = self->data + (s32)self->pos;
        FUN_0032dc08(self, self->f4C0, self->f4BC, self->f4B8, 0);
        break;
    case 2: {
        s32 id;

        FUN_0032aea8(self);
        id = rd16(self);
        lib_sprintf(D_006D5650, D_003ECFD0, id, rd16(self));
        FUN_0032da58(self, id);
        break;
    }
    }
}
