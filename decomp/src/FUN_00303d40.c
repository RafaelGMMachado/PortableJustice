#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Node {
    struct Node *next;
    s32 f4;
    s32 f8;
    void *obj;
} Node;
typedef struct List { Node *head; s32 rest[3]; } List;
typedef struct Self {
    s32 until;
    s32 f4;
    s32 f8;
    void *voice;
    void *key;
    s32 again;
} Self;

extern s32 D_003F736C;
extern s32 FUN_00108860(void *, void *, void *, s32);
extern void *FUN_00108660(void *, s32, f32);
#ifdef __mips__
extern void FUN_00322348(f32, V3 *, f32, void *, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, void *, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern void FUN_00163408(f32, f32, void *, Obj *, s32, s32, s32, s32, s32);
extern void list_free_all(List *);

typedef Obj *(*GetFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Obj *o) { Obj *a = GET(o, 36); return GET(a, 8); }
static inline Obj *pos(Obj *o) { Obj *p = part(o); return GET(p, 11); }

s32 TheKeyStateAttack_SpinAttack_v5(Self *self, Obj *actor)
{
    if (self->voice != 0) {
        if (FUN_00108860(pos(actor), self->key, self->voice, 1) == 0) {
            self->voice = 0;
            self->again ^= 1;
            if (self->again) {
                self->voice = FUN_00108660(self->key, 3, 14.0f / 15.0f);
            }
        }
    }
    if (self->again) {
        List list;
        V3 p;

        list.head = 0;
        p = *(V3 *)GET(actor, 1);
#ifdef __mips__
        FUN_00322348(54.0f, &p, -1.0f, GET(actor, 3), 0.0f, (s64)0x8000 << 20, &list, 0, 0, 0, 0);
#else
        FUN_00322348(&p, 54.0f, GET(actor, 3), -1.0f, 0.0f, (s64)0x8000 << 20, &list, 0, 0, 0, 0);
#endif
        {
            Node *n;

            for (n = list.head; n != 0; n = n->next) {
                FUN_00163408(40.0f, 40.0f, n->obj, actor, 0x10000021, 0, 0, 0, 0);
            }
        }
        list_free_all(&list);
    }
    return D_003F736C < self->until;
}
