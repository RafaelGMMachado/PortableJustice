/* Construtor derivado: chama a base, define vtable e valores iniciais, copia o texto de 13 bytes
 * de D_003CFCA8 para o membro +0x654 e registra o trio de ids (0x43, 0x5B, 0x66). */
#include "../include/function_names.h"
typedef struct Obj0016ddf0 {
    char pad0[0x534];
    int f534;
    char pad538[0x64C - 0x538];
    const void *vtable;
    int f650;
    int name[4];
    char pad664[0x758 - 0x664];
    int f758;
    int f75C;
    unsigned char f760;
    char pad761[0x864 - 0x761];
    int f864;
} Obj0016ddf0;

extern void HUDMessage_construct(Obj0016ddf0 *self);
extern void FUN_0016b870(Obj0016ddf0 *self, int a, int b, int c);
extern char D_003B6408[];
extern int D_003CFCA8[];

Obj0016ddf0 *HUDBriefMessage_construct(Obj0016ddf0 *self)
{
    HUDMessage_construct(self);
    self->f650 = 0;
    self->vtable = D_003B6408;
    self->f758 = -1;
    self->f864 = -1;
    self->f534 = 3;
    self->f75C = 0;
    self->f760 = 0;
    __builtin_memcpy(self->name, D_003CFCA8, 13);
    FUN_0016b870(self, 0x43, 0x5B, 0x66);
    return self;
}
