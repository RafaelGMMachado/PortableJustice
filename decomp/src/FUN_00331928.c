#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE {
    s16 d;
    s16 pad;
    void (*f)();
} VE;

typedef struct Item {
    s32 type;
    u16 id;
    char pad6[0x26];
    char *vtbl;
} Item;

typedef struct Node {
    u32 kind;
    Item *item;
    char pad8[0x10];
    s32 flags;
    char pad1C[0x48];
    s32 param;
    char pad68[4];
    struct Node *next;
} Node;

typedef struct Entry {
    s32 unk0;
    Node *list;
} Entry;

typedef struct Obj {
    char pad0[0x50];
    Entry *entries;
    u16 count;
    char pad56[0x2E];
    struct Obj *parent;
    char pad88[4];
    void *unk8C;
} Obj;

typedef struct Created {
    char pad0[0x2C];
    char *vtbl;
    Obj *child;
} Created;

typedef struct Mgr {
    char pad0[0x8C];
    void *unk8C;
} Mgr;

extern Mgr *D_003FA164;

extern s32 FUN_00331ad0(Obj *, s32, Item *);
extern void *FUN_0017c778(s32);
extern Created *FSprite_construct_0033cee0(void *, Item *, s32);
extern Mgr *FUN_0032eea8(Mgr *, s32);
extern void FUN_00331868(Obj *, Obj *, Item *, u16);
extern s32 FUN_00331da0(Obj *, void *, u16);
extern void FUN_00331c70(Obj *, Item *);

static inline void destroy(Created *c)
{
    VE *e = (VE *)(c->vtbl + 8);
    ((void (*)(void *, s32))e->f)((char *)c + e->d, 3);
}

void FUN_00331928(Obj *self)
{
    u16 i;

    for (i = 0; i < self->count; i++) {
        Node *node;

        for (node = self->entries[i].list; node != 0; node = node->next) {
            Item *item = node->item;

            if (item == 0) {
                continue;
            }
            if (item->type == 3) {
                if (node->kind < 2 && (node->flags & 0x20) &&
                    !FUN_00331ad0(self, node->param, item)) {
                    Created *c = FSprite_construct_0033cee0(FUN_0017c778(0x50), item, node->param);

                    if (c != 0) {
                        Obj *child = c->child;

                        if (child != 0) {
                            void *v = FUN_0032eea8(D_003FA164, 0)->unk8C;

                            child->parent = self;
                            child->unk8C = v;
                            FUN_00331868(self, child, item, i);
                            FUN_00331928(child);
                        } else {
                            destroy(c);
                        }
                    }
                }
            } else if (item->type == 5) {
                VE *e = (VE *)(item->vtbl + 0xA0);
                void *r = ((void *(*)(void *))e->f)((char *)item + e->d);

                if (!FUN_00331da0(self, r, item->id)) {
                    FUN_00331c70(self, item);
                }
            }
        }
    }
}
