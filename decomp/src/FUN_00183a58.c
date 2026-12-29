#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct Obj Obj;

typedef struct { s16 delta, index; V3 *(*fn)(void *); } VPos;
typedef struct { s16 delta, index; void (*fn)(void *); } VUpd;
typedef struct { s16 delta, index; void (*fn)(void *, s32); } VDel;

typedef struct {
    char p0[8];
    VPos pos;       /* +0x08 */
    char p1[0x98];
    VDel del;       /* +0xA8 após o ajuste */
    char p2[8];
    VUpd upd;       /* +0xB8 */
} Vt;

struct Obj { Vt *vt; char p[0x28]; s32 name; };

typedef struct Node { struct Node *next; struct Node *prev; s32 x8; Obj *obj; } Node;
typedef struct { Node *head; Node *cur; s32 x8; s32 xC; u64 mask; } Iter;

extern s32 D_003F736C;
extern s32 D_003F7D9C;
extern s8 D_003F7D52;
extern u64 D_003F7D88;
extern V3 D_006BC900;
extern const char D_003D1C28[];
extern Node *D_003FAF40;
extern Node *D_005CE840[15];
extern Node *D_005CE880[60];
extern Node *D_005DCA70[120][120];

asm(".extern D_003F7D9C, 4");
asm(".extern D_003F7D52, 1");
asm(".extern D_003F7D88, 8");

void FUN_00182188(void);
s32 FUN_0017b3d8(void);
s64 actor_get_flags(Obj *);
void debug_print(s32, const char *, s32);
s32 game_is_paused(void);
void FUN_00174ce0(Iter *, Node **, u64);
void FUN_00174dc8(Iter *);
void FUN_00174d78(Iter *, s32);
void FUN_00196cc0(void);

static inline f32 dist2(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline void update_list(Iter *it, Node **list)
{
    Node *n;
    Iter *p = it;

    FUN_00174ce0(p, list, D_003F7D88);
    for (n = it->cur; n; n = it->cur) {
        Obj *o = n->obj;
        actor_get_flags(o);
        o->vt->upd.fn((char *)o + o->vt->upd.delta);
        FUN_00174dc8(p);
    }
    FUN_00174d78(it, 2);
}

void task_runObjects(void)
{
    s32 i, t, x, y;
    Node *n;

    FUN_00182188();
    if (!(D_003F736C & 0x3F))
        D_003F7D9C = FUN_0017b3d8();
    if (D_003F7D9C < 300) {
        t = (D_003F736C << 4) & 0x0FFFFFFF;
        x = t % 120;
        y = (t / 120) % 120;
        for (i = 15; i >= 0; i--) {
            x++;
            if (x >= 120) {
                x = 0;
                y++;
                if (y >= 120)
                    y = 0;
            }
            for (n = D_005DCA70[y][x]; n; n = n->next) {
                Obj *o = n->obj;
                V3 pos = *o->vt->pos.fn((char *)o + o->vt->pos.delta);
                if (actor_get_flags(o) & 0x01000000) {
                    if (D_003F7D52 != 0 || dist2(&pos, &D_006BC900) > 230400.0f) {
                        debug_print(1, D_003D1C28, o->name);
                        if (o)
                            o->vt->del.fn((char *)o + o->vt->del.delta, 3);
                        break;
                    }
                }
            }
        }
    }
    if (game_is_paused() == 0) {
        Iter a;
        Iter b;
        Iter c;

        update_list(&a, &D_003FAF40);
        update_list(&b, &D_005CE840[D_003F736C % 15]);
        update_list(&c, &D_005CE880[D_003F736C % 60]);
        FUN_00196cc0();
    }
}
