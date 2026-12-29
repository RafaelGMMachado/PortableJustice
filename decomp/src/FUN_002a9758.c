/* Hypothesis: destructor; drops list nodes, releases the handle at +0x160, stops the
 * sound and destroys the sub-object at +0x118. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node {
    struct Node *next;
    s32 f4;
    s32 f8;
    void *fC;
} Node;

typedef struct Sub {
    Node *head;            /* 0x00 (0x118) */
    void *h4;              /* 0x04 */
    s32 f8;
    void *fC;              /* 0x0C */
    void *vt;              /* 0x10 */
} Sub;

typedef struct Self {
    void *vt;              /* 0x00 */
    char pad4[0x118 - 4];
    Sub sub;               /* 0x118 */
    char pad12C[0x158 - 0x12C];
    void *h158;            /* 0x158 */
    void *h15C;            /* 0x15C */
    void *h160;            /* 0x160 */
    char pad164[0x16C - 0x164];
    void *f16C;            /* 0x16C */
    char pad170[0x17C - 0x170];
    s32 sound;             /* 0x17C */
    s32 playing;           /* 0x180 */
} Self;

extern char D_003C1780[];
extern char D_003C17A8[];
extern char D_003C2B08[];
extern void FUN_0018e298(void *);
extern void FUN_00182110(void *);
extern s32 FUN_002a0cb0(void *);
extern void FUN_002a0d08(void *, s32);
extern void *handle_target(void **);
extern void handle_set(void **, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002ca790(void *, s32, s32);
extern void FUN_001a4038(s32);
extern void list_free_all(void *);
extern void Breakable_destroy(Self *, s32);
extern void FUN_0017b3b0(Self *);

static inline void sub_dtor(Sub *s)
{
    s->vt = D_003C2B08;
    list_free_all(&s->h4);
    list_free_all(s);
}

void ScientificTank_destroy(Self *self, s32 flags)
{
    Node *n;
    Sub *sub;
    void **h;

    self->sub.vt = D_003C1780;
    self->vt = D_003C17A8;
    FUN_0018e298(self->f16C);
    for (n = self->sub.head; n != 0; n = n->next) {
        if (n->fC != 0) {
            FUN_00182110(n->fC);
        }
    }
    sub = &self->sub;
    if (FUN_002a0cb0(sub->fC) != 0) {
        FUN_002a0d08(sub->fC, 0);
    }
    h = &self->h160;
    if (self->h160 != 0) {
        void *o = handle_target(h);

        FUN_00188fd0(o, actor_get_flags(handle_target(h)) & ~0x200200);
        FUN_002ca790(handle_target(h), 3, 0);
        handle_set(h, 0);
    }
    if (self->playing != 0) {
        FUN_001a4038(self->sound);
        self->sound = 0;
    }
    list_free_all(h);
    list_free_all(&self->h15C);
    list_free_all(&self->h158);
    sub_dtor(sub);
    Breakable_destroy(self, 0);
    if (flags & 1) {
        FUN_0017b3b0(self);
    }
}
