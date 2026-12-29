/* FUN_00275678: atualização de um personagem que segue um caminho: escolhe o próximo nó, conta o tempo
 * conforme a vida, procura objetos próximos e liga a flag de perseguição. Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj Obj;
typedef struct VE { s16 d; s16 pad; void *f; } VE;

typedef struct Node {
    V3 pos;
    char _0C[0x30];
    s32 index;      /* 0x3C */
} Node;

typedef struct Walker {
    V3 *pos;        /* 0x00 */
    s32 _04[3];
    char _10[4];
    char *name;     /* 0x14 */
    s32 _18;
    s32 path;       /* 0x1C */
    s32 node;       /* 0x20 */
    char _24[0x14];
} Walker;

struct Obj {
    VE *vt;
    char _04[0x60];
    f32 z;          /* 0x64 */
    char _68[8];
    s32 deadline;   /* 0x70 */
    s16 node;       /* 0x74 */
    char _76[0x22];
    V3 goal;        /* 0x98 */
    char _A4[0x10C];
    s16 state;      /* 0x1B0 */
    char _1B2[0x1E];
    s64 flags;      /* 0x1D0 */
    char _1D8[8];
    f32 f1E0;
    f32 f1E4;
    char _1E8[0x24];
    s32 clock;      /* 0x20C */
    char _210[0xC];
    s16 wait;       /* 0x21C */
    char _21E[0x2E];
    V3 dest;        /* 0x24C */
    f32 radius;     /* 0x258 */
};

typedef struct Slot { char _00[0x6C]; Obj *obj; char _70[0x48]; } Slot;

typedef struct Cell { s32 v; } Cell;

extern char D_003E3A00[];
extern s32 D_003FAA60;
extern s32 D_003F736C;
extern Cell D_003F78A0;
extern Cell D_003F78A4;
extern Cell D_003F78A8;
extern s32 D_003FABD0;
extern s32 D_003FABD8[2];
extern Slot D_006C2D60[];

extern float sqrtf(float);
extern void FUN_002576d8(void *, s32, s32, s32, s32);
extern void FUN_00257858(void *, s32, s32, s32, s32);
extern char *FUN_001889d8(void *, char *, s32);
extern void *FUN_00275660(Walker *);
extern void FUN_00167038(Walker *, char *, V3 *);
extern s32 FUN_00166820(char *);
extern void FUN_00167090(Walker *);
extern Node *FUN_00167208(s32, s32);
extern s32 FUN_00162a20(V3 *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_00276a90(void *);
extern void FUN_00182110(void *);

#define VENT(o, off) ((VE *)((char *)(o)->vt + (off)))
#define VC(T, o, off) ((T)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d)
#define VC1(T, o, off, a) ((T)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d, a)

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef V3 *(*PFV)(void *);
typedef void (*PFSF)(void *, f32);
typedef void (*PFVP)(void *, V3 *);

static inline Obj *stats(Obj *o) { return (Obj *)VC(PFP, o, 0x150); }
static inline f32 life(Obj *o) { Obj *p = stats(o); return VC(PFF, p, 0x68); }
static inline void setspeed(Obj *p, f32 v) { VC1(PFSF, p, 0x70, v); }
static inline V3 *getpos(Obj *o) { return VC(PFV, o, 8); }

s32 FUN_00275678(Obj *self)
{
    FUN_002576d8(VC(PFP, self, 0x138), -2, -2, -2, -2);
    FUN_00257858(VC(PFP, self, 0x138), -2, -2, -2, -2);

    if (self->flags & 0x20000) {
        char *name = FUN_001889d8(self, D_003E3A00, 0);
        if (name) {
            Walker w;
            V3 pos;
            Node *n;

            FUN_00275660(&w);
            pos = *getpos(self);
            FUN_00167038(&w, name, &pos);
            w.path = FUN_00166820(name);
            if (self->node == -1)
                FUN_00167090(&w);
            else
                w.node = self->node;
            n = FUN_00167208(w.path, w.node);
            if (n) {
                f32 dx = pos.x - n->pos.x;
                f32 dy = pos.y - n->pos.y;
                if (sqrtf(dx * dx + dy * dy) < 48.0f) {
                    n = FUN_00167208(w.path, w.node + 1);
                    self->goal = n->pos;
                    self->dest = self->goal;
                    self->deadline = self->clock + 600;
                    self->node = n->index;
                } else {
                    self->goal = n->pos;
                    self->dest = self->goal;
                    if (self->node != (u8)n->index) {
                        self->deadline = self->clock + 600;
                        self->node = n->index;
                    }
                    if ((u8)n->index == self->node && self->deadline < self->clock &&
                        !FUN_00162a20(&pos, 1000.0f))
                        VC1(PFVP, self, 0x10, &self->dest);
                }
            }
        }
    }

    if (self->wait)
        self->wait--;

    if (!(life(self) <= 0.0f)) {
        if (life(self) > 0.0f && life(self) < 1.0f) {
            s32 a = (s32)((1.0f - life(self)) * 60.0f);
            s32 b = (s32)(life(self) * 60.0f);
            if ((a && life(self) >= 0.5f && D_003F736C % a) || (b && !(D_003F736C % b)))
                self->clock++;
        } else
            self->clock++;
    }

    if (D_003FAA60 & 0x100) {
        if (actor_get_flags(self) & 0x100000)
            setspeed(stats(self), 0.8333333f);
        else
            setspeed(stats(self), 0.71666664f);
    }

    if ((s32)(self->flags & 1) && !FUN_00276a90(self)) {
        s32 found = 0;
        if ((actor_get_flags(self) & 0x10) && !(actor_get_flags(self) & 0x800000)) {
            s32 i;
            for (i = 0; i < D_003FABD0; i++) {
                V3 p, q;
                p = *getpos(self);
                q = *getpos(D_006C2D60[D_003FABD8[i]].obj);
                if (D_006C2D60[D_003FABD8[i]].obj) {
                    f32 dx = q.x - p.x;
                    f32 dy = q.y - p.y;
                    f32 dz = q.z - p.z;
                    if (dx * dx + dy * dy + dz * dz < self->radius * self->radius) {
                        found = 1;
                        if (!(self->flags & 0x100000)) {
                            self->flags |= 0x100000;
                            D_003F78A8.v = 0;
                            D_003F78A4.v = 0;
                            D_003F78A0.v = 0;
                        } else {
                            D_003F78A4.v = (s32)self->f1E4;
                            D_003F78A0.v = (s32)self->f1E0;
                        }
                        break;
                    }
                }
            }
        }
        if (!found && (self->flags & 0x100000)) {
            D_003F78A0.v = 0;
            D_003F78A4.v = 0;
            self->flags &= ~0x100000;
        }
    }

    self->z = getpos(self)->z;
    if ((self->flags & 0x8000) && !(actor_get_flags(self) & 0x10) && self->state == 0x14) {
        FUN_00188fd0(self, actor_get_flags(self) | 0x4200000);
        FUN_00182110(self);
    }
    return 0;
}
