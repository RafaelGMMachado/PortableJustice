#include "../include/function_names.h"
#include "../include/common.h"

struct Item;
struct VEnt {
    s16 delta;
    s16 index;
    void *(*fn)();
};
struct Sprite {
    char pad[0x84];
    void *parent;
};
struct Item {
    int type;
    u16 id;
    char pad6[0x2C - 6];
    struct VEnt *vtbl;          /* 0x2C */
    struct Sprite *sprite;      /* 0x30 */
};
struct M { float v[6]; };
struct C { float v[8]; };
struct Cmd {
    int type;
    struct Item *obj;           /* 0x04 */
    u16 depth;                  /* 0x08 */
    char padA[0x18 - 0xA];
    int flags;                  /* 0x18 */
    struct M m;                 /* 0x1C */
    struct C c;                 /* 0x34 */
    s64 color;                  /* 0x58 */
    u16 ratio;                  /* 0x60 */
    char *name;                 /* 0x64 */
    void *script;               /* 0x68 */
    struct Cmd *next;           /* 0x6C */
};
struct Frame {
    char *name;
    struct Cmd *list;
};
struct O {
    char pad0[0x50];
    struct Frame *frames;       /* 0x50 */
    u16 count;                  /* 0x54 */
    u16 u56;
    u16 u58;
    u16 target;                 /* 0x5A */
    u16 u5C[2];
    int state;                  /* 0x60 */
    char pad64[0x0C];
    s64 status;                 /* 0x70 */
};

extern int D_003FA1AC;
extern char D_003ED9F0[];
extern char D_003EDA18[];
extern char D_003EDA50[];
extern void debug_print(int level, const char *fmt, ...);
extern void FUN_00334b58(struct O *o, void *script);
extern struct Item *FUN_00331b40(struct O *o, const char *name, struct Item *item);
extern struct Item *FUN_00331da0(struct O *o, const char *name, u16 id);
extern struct Item *FUN_00331c70(struct O *o, struct Item *item);
extern void FUN_00328630(struct O *o, struct Item *obj, u16 depth, struct M *m, struct C *c, s64 color, u16 ratio);
extern void FUN_00328880(struct O *o, struct Item *obj, u16 depth);
extern struct Item *FUN_00328910(struct O *o, u16 depth);
extern void FUN_00332028(struct O *o, u16 n);

#define VFN(o, i) ((o)->vtbl[i].fn)
#define VTHIS(o, i) ((char *)(o) + (o)->vtbl[i].delta)

static inline void restart(struct Item *o)
{
    VFN(o, 26)(VTHIS(o, 26));
}

static inline char *get_name(struct Item *o)
{
    return VFN(o, 20)(VTHIS(o, 20));
}

int FUN_00332418(struct O *o, u16 frame, int run)
{
    int result = 0;
    u16 ratio = 0;
    struct Cmd *cmd;
    char tmp[16];
    struct Item *child;

    if (D_003FA1AC || frame >= o->count) {
        return 0;
    }
    o->status = 0;
    for (cmd = o->frames[frame].list; cmd; cmd = cmd->next) {
        switch (cmd->type) {
        case 4:
            if (run) {
                FUN_00334b58(o, cmd->script);
            }
            break;
        case 0:
        case 1: {
            struct Item *obj = 0;
            struct M *m;
            struct C *c;
            int flags = cmd->flags;

            if (flags & 2) {
                obj = cmd->obj;
            }
            if (!(flags & 4)) {
                m = 0;
            } else {
                m = &cmd->m;
            }
            if (!(flags & 8)) {
                c = 0;
            } else {
                c = &cmd->c;
            }
            if (flags & 0x40) {
                ratio = cmd->ratio;
            }
            if (flags & 0x20) {
                if (obj && obj->type == 3) {
                    struct Item *r = FUN_00331b40(o, cmd->name, obj);

                    if (r) {
                        if (frame) {
                            restart(r);
                        }
                        FUN_00328630(o, r, cmd->depth, m, c, cmd->color, ratio);
                    } else {
                        debug_print(0x40000, D_003ED9F0, cmd->name);
                    }
                } else {
                    debug_print(0x40000, D_003EDA18);
                }
            } else if (obj && obj->type == 5) {
                struct Item *v = FUN_00331da0(o, get_name(obj), obj->id);

                if (!v) {
                    v = FUN_00331c70(o, obj);
                }
                if (v) {
                    FUN_00328630(o, v, cmd->depth, m, c, cmd->color, ratio);
                }
            } else {
                if (obj && obj->type == 3) {
                    obj->sprite->parent = o;
                }
                FUN_00328630(o, obj, cmd->depth, m, c, cmd->color, ratio);
            }
            result = 1;
            break;
        }
        case 2: {
            child = cmd->obj;

            if (!child) {
                debug_print(0x40000, D_003EDA50);
            } else {
                FUN_00328880(o, child, cmd->depth);
                restart(child);
                if (run) {
                    result = 1;
                }
            }
            break;
        }
        case 3: {
            child = FUN_00328910(o, cmd->depth);

            if (child) {
                restart(child);
                if (run) {
                    result = 1;
                }
            }
            break;
        }
        }
    }
    if ((o->status & 2) || (int)(o->status & 1)) {
        if (o->target < o->count) {
            FUN_00332028(o, o->target);
            if (o->target != frame) {
                if (!o->state) {
                    FUN_00332418(o, o->target, 1);
                }
                result = 1;
            }
        }
    }
    return result;
}
