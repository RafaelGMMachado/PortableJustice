#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
typedef struct Alvo { char pad[0x278]; int f278; int f27C; } Alvo;
typedef struct Self { Alvo *alvo; } Self;
extern char D_003E9A70[];
extern char *D_003F9D30;
asm(".extern D_003F9D30, 4");
void *lump_get_entry(char *, char *, int);
void FUN_001a43f8(void *, Alvo *, float);
s64 actor_get_flags(Alvo *);
void FUN_00188fd0(Alvo *, s64);

void TheKeyStateTeleport_v2(Self *self) {
    FUN_001a43f8(lump_get_entry(D_003E9A70, D_003F9D30, 1), self->alvo, 1.0f);
    self->alvo->f278 = 0;
    self->alvo->f27C = 0;
    FUN_00188fd0(self->alvo, actor_get_flags(self->alvo) & ((((s64)(int)0xBFFFFFFB) << 7) | 0x7F));
}
