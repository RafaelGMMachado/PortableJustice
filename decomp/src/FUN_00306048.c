/* FUN_00306048: consulta o item atual (0..7) e, se recusar, limpa o byte "ocupado" do bloco de informacoes. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 delta; s16 pad; s32 (*fn)(void *, void *); } VE;
typedef struct Item { u8 p0[8]; VE *vt; } Item;
typedef struct Info { u8 p0[0x59]; u8 busy; } Info;
typedef struct Obj { Info *info; u8 p4[0x10C]; Item *item[8]; u8 p130[4]; s32 cur; } Obj;

static inline s32 big(s32 i) { return i >= 8; }
static inline s32 use(Item *o, void *arg) {
    VE *e = &o->vt[4];
    return e->fn((char *)o + e->delta, arg);
}

void GuardianAttackState_v3(Obj *self) {
    s32 i = self->cur;

    if (i >= 0 && !big(i)) {
        if (!use(self->item[i], self->info)) self->info->busy = 0;
    }
}
