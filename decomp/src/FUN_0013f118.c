/* FUN_0013f118: EffectPlaySound, atualizacao por quadro: espera o atraso, toca o som (no ponto ou no
 * ator), conta a duracao e o para. Devolve 0 quando o efeito acaba. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Ref {
    char p00[0xC];
    void *ptr;           /* 0x0C */
} Ref;

typedef struct Handle {
    Ref *ref;
} Handle;

typedef struct V3 { f32 x, y, z; } V3;

/* EffectPlaySound */
typedef struct Self {
    s32 f00;
    Handle actor;        /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s32 keep;            /* 0x0C */
    s32 has_pos;         /* 0x10 */
    s32 stop_dead;       /* 0x14 */
    char *file;          /* 0x18 */
    char *bank;          /* 0x1C */
    s32 delay;           /* 0x20 */
    s32 time;            /* 0x24 */
    s32 voice;           /* 0x28 */
    V3 pos;              /* 0x2C */
} Self;

extern char D_003CB088[];

extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern void FUN_001a4038(s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern void debug_print(s32, char *, ...);

/* delete self: destrutor virtual (vptr em +8) com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
}

s32 EffectPlaySound_v2(Self *self)
{
    if (self->stop_dead && (actor_get_flags(handle_target(&self->actor)) & 0x800000)) {
        if (self->voice != -1)
            FUN_001a4038(self->voice);
        self->voice = -1;
    } else if (self->voice == -1) {
        void *snd;

        if (self->delay) {
            self->delay--;
            goto alive;
        }
        snd = lump_get_entry(self->bank, self->file, 1);
        if (self->has_pos) {
            V3 p = self->pos;

            self->voice = FUN_001a4640(snd, &p, 1.0f);
        } else {
            self->voice = FUN_001a43f8(snd, handle_target(&self->actor), 1.0f);
        }
        if (self->voice == -1) {
            debug_print(0x1000, D_003CB088);
        } else if (self->keep == 0) {
            self->voice = -1;
        } else {
            FUN_001a36b8(self->voice);
            return 1;
        }
    } else {
        if (self->time) {
            self->time--;
            goto alive;
        }
        FUN_001a4038(self->voice);
        self->voice = -1;
    }
    self_delete(self);
    return 0;
alive:
    return 1;
}
