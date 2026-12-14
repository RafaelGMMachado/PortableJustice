typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;

typedef struct Elem {
    char pad0[12];
    u16 h;
    char padE[2];
    const void *vtbl;
} Elem;

typedef struct VEnt {
    s16 delta;
    s16 index;
    s32 (*fn)(void *self, Elem *e, s32 flag);
} VEnt;

typedef struct Obj {
    s8 cur;
    char pad1[3];
    s32 slot[22];
    Elem elem[22];
    const VEnt *vtbl;
} Obj;

extern void FUN_0019d0c0(Elem *dst, const Elem *src);

#define VCALL2(o, e, f) ((o)->vtbl[2].fn((char *)(o) + (o)->vtbl[2].delta, (e), (f)))

static inline void elem_copy(Elem *d, const Elem *s) {
    FUN_0019d0c0(d, s);
    d->h = s->h;
}

void FUN_003812a8(Obj *self) {
    s32 changed;
    s32 i;
    s32 free;

    changed = 0;
    for (self->cur = 0; self->cur < 22; self->cur++) {
        if (self->slot[self->cur] >= 2) {
            self->slot[self->cur]--;
            VCALL2(self, &self->elem[self->cur], 0);
        } else if (self->slot[self->cur] >= 0) {
            self->slot[self->cur] = VCALL2(self, &self->elem[self->cur], 1);
            if (self->slot[self->cur] == -1) {
                changed = 1;
            }
        }
    }
    self->cur = 0;
    if (changed) {
        free = -1;
        for (i = 0; i < 22; i++) {
            if (self->slot[i] == -1) {
                free = i;
            } else if (self->slot[i] >= 0 && free != -1) {
                self->slot[free] = self->slot[i];
                elem_copy(&self->elem[free], &self->elem[i]);
                self->slot[i] = -1;
                free = i;
            }
        }
    }
}
