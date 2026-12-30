/* Passo de um ataque: enquanto ativo, move o objeto e golpeia o alvo atingido; depois conta o
 * tempo e, ao zerar, explode em area. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Node {
    struct Node *next;
    s32 f4;
    s32 f8;
    void *obj;
} Node;
typedef struct List { Node *head; s32 rest[3]; } List;

typedef struct Self {
    VEnt *vt;
    u8 pad4[0xA4];
    u8 sub[0x1E8];      /* 0x0A8 */
    u64 lo : 2;         /* 0x290 */
    u32 timer : 16;
    u64 rest : 46;
} Self;

typedef void *(*PtrFn)(void *);
typedef void (*DirFn)(V3 *, void *);
typedef f32 (*FloatFn)(void *);
typedef void (*VelFn)(void *, Self *, V3 *);
typedef s32 (*AngFn)(void *);

extern s32 StandardSlave_v9(void *);
extern s32 StandardSlave_v10(void *);
extern s32 FUN_00186828(Self *self, V3 *dir, Self *by, s32 a, void **hit, s32 b);
#ifdef __mips__
extern void FUN_00155c80(f32, V3 *, s32, s32, s32, s32);
#else
extern void FUN_00155c80(V3 *, f32, s32, s32, s32, s32);
#endif
extern void FUN_00163408(f32, f32, void *, Self *, s32, s32, s32, s32, s32);
extern void FUN_00182110(Self *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(f32, V3 *, f32, s32, f32, s64, List *, Self *, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, Self *, s32, s32, s32);
#endif
extern void list_free_all(List *);

static inline V3 *get_pos(Self *o) {
    VEnt *e = &o->vt[1];
    return ((PtrFn)e->f)((char *)o + e->d);
}

static inline s32 get_angle(Self *o) {
    VEnt *e = &o->vt[3];
    return ((AngFn)e->f)((char *)o + e->d);
}

static inline Obj *get_body(Self *o) {
    VEnt *e = &o->vt[35];
    return ((PtrFn)e->f)((char *)o + e->d);
}

void FUN_002fc3e8(Self *self)
{
    void *sub = self->sub;
    union { V3 v; List list; } u;
    V3 p;
    V3 from;
    struct { void *p; } hit;
    s64 mask;

    if (StandardSlave_v9(sub)) {
        s32 ok;

        hit.p = 0;

        {
            Obj *body = get_body(self);
            VEnt *e = &body->vt[5];

            ((DirFn)e->f)(&u.v, (char *)body + e->d);
        }
        {
            Obj *body = get_body(self);
            VEnt *e = &body->vt[9];

            u.v.z += ((FloatFn)e->f)((char *)body + e->d);
        }
        ok = FUN_00186828(self, &u.v, self, 0, &hit.p, 0);
        {
            Obj *body = get_body(self);
            VEnt *e = &body->vt[6];

            ((VelFn)e->f)((char *)body + e->d, self, &u.v);
        }
        if (ok) {
            p = *get_pos(self);
#ifdef __mips__
            FUN_00155c80(2.0f, &p, 0, 0, 0, 0);
#else
            FUN_00155c80(&p, 2.0f, 0, 0, 0, 0);
#endif
            if (hit.p)
                FUN_00163408(50.0f, 50.0f, hit.p, self, 0x8000000, 0, 0, 0, 0);
            FUN_00182110(self);
        }
    } else if (!StandardSlave_v10(sub) && !StandardSlave_v9(sub)) {
        if (--self->timer == 0) {
            u.v = *get_pos(self);
#ifdef __mips__
            FUN_00155c80(2.0f, &u.v, 0, 0, 0, 0);
#else
            FUN_00155c80(&u.v, 2.0f, 0, 0, 0, 0);
#endif
            mask = ((s64)0xC002 << 22) | 0x200;
            {
                Node *n;

                u.list.head = 0;
                FUN_00181bb8(&mask);
                from = *get_pos(self);
#ifdef __mips__
                FUN_00322348(96.0f, &from, -1.0f, get_angle(self), 0.0f, (s64)0x8000 << 20, &u.list, self, 0, 0, 0);
#else
                FUN_00322348(&from, 96.0f, get_angle(self), -1.0f, 0.0f, (s64)0x8000 << 20, &u.list, self, 0, 0, 0);
#endif
                FUN_00181bd0();
                for (n = u.list.head; n != 0; n = n->next) {
                    FUN_00163408(50.0f, 50.0f, n->obj, self, 0x8000000, 0, 0, 0, 0);
                }
                FUN_00182110(self);
                list_free_all(&u.list);
            }
        }
    }
}
