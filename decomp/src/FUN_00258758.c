/* FUN_00258758: atualiza um personagem no quadro: anda, segue o chao quando esta preso a ele e devolve 1 se
   alguma parte tratou o comando. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 pad; void *(*f)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { f32 x, y, z; } V3;
typedef struct { char pad0[8]; V3 vel; u16 turn; } Cmd;

extern s32 D_003F7368;
extern s32 D_003F7DC8;
extern void FUN_00257660(Obj *);
extern s32 FUN_00186828(Obj *, V3 *, s32, s32, s32, s32);
extern f32 FUN_001b59c8(s32, Obj *);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern f32 world_ground_height(s32, V3 *, f32);

static inline f32 fmax_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline V3 *pos(Obj *o) { return (V3 *)o->vt[1].f((char *)o + o->vt[1].d); }
static inline Obj *part(Obj *o, s32 n) { return (Obj *)o->vt[n].f((char *)o + o->vt[n].d); }
static inline s32 send(Obj *o, s32 n, Cmd *c) { return ((s32 (*)(void *, Cmd *))o->vt[n].f)((char *)o + o->vt[n].d, c); }
static inline s32 geti(Obj *o, s32 n) { return ((s32 (*)(void *))o->vt[n].f)((char *)o + o->vt[n].d); }
static inline f32 getf(Obj *o, s32 n) { return ((f32 (*)(void *))o->vt[n].f)((char *)o + o->vt[n].d); }

s32 FUN_00258758(Obj *self, Cmd *cmd)
{
    s32 r = 0;
    V3 pad; /* vaga de 16 bytes sem uso no original */
    if (send(part(self, 35), 2, cmd)) r = 1;
    FUN_00257660(self);
    send(part(self, 36), 2, cmd);
    if (send(part(self, 42), 8, cmd)) r = 1;
    if (!geti(part(self, 38), 10)) {
        VEnt *e = &self->vt[4];
        char *t = (char *)self + e->d;
        ((void (*)(void *, s16))e->f)(t, cmd->turn + geti(self, 3));
        if (v3_dot(&cmd->vel, &cmd->vel) > 0.01f) FUN_00186828(self, &cmd->vel, 0, 0, 0, 0);
    } else {
        f32 h = fmax_(6.0f, getf(self, 5) * 0.5f);
        V3 p;
        if (D_003F7DC8) {
            Obj *o = part(self, 39);
            VEnt *e = &o->vt[17];
            char *t = (char *)o + e->d;
            ((void (*)(void *, f32))e->f)(t, FUN_001b59c8(D_003F7368, self));
        } else {
            Obj *o = part(self, 39);
            VEnt *e = &o->vt[17];
            char *t = (char *)o + e->d;
            { V3 *q = pos(self); s32 g = D_003F7368; p = *q; ((void (*)(void *, f32))e->f)(t, FUN_001b5610(g, &p, h)); }
        }
        if (getf(part(self, 39), 16) < -100000.0f) {
            Obj *o = part(self, 39);
            VEnt *e = &o->vt[17];
            char *t = (char *)o + e->d;
            { V3 *q = pos(self); s32 g = D_003F7368; p = *q; ((void (*)(void *, f32))e->f)(t, world_ground_height(g, &p, h)); }
        }
    }
    send(part(self, 37), 6, cmd);
    return r;
}
