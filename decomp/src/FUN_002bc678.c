#include "../include/function_names.h"
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Ev {
    s32 h0;
    s32 h4;
    char *vt;     /* 0x8 */
    u16 hC;
    u16 hE;
    u8 h10;       /* 0x10 */
    char pad11[0xF];
} Ev;

typedef struct Self {
    char *vt;
    s32 h4;
    Ev ev;         /* 0x8 */
    char pad28[0xC];
    u32 flags;     /* 0x34 */
} Self;

typedef struct Info {
    char pad[0x10];
    u8 tipo;
} Info;

extern u32 D_003FAA60;
extern char D_003B57F0[];
extern u64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
extern void ScriptFunction_construct_0019d000(Ev *);
extern void ScriptFunction_destroy(Ev *, s32);
extern void FUN_0019d0c0(Ev *, Ev *);

#define VT(o, off) ((VE *)((o)->vt + (off)))

static inline Info *info(Self *s) {
    return ((Info *(*)(void *))VT(s, 0x50)->fn)((char *)s + VT(s, 0x50)->d);
}

static inline void reinicia(Ev *dst) {
    Ev t;

    ScriptFunction_construct_0019d000(&t);
    t.vt = D_003B57F0;
    t.hC = 0;
    t.hE = 0;
    t.h10 = 0;
    FUN_0019d0c0(dst, &t);
    dst->hC = t.hC;
    dst->hE = t.hE;
    dst->h10 = t.h10;
    t.vt = D_003B57F0;
    ScriptFunction_destroy(&t, 2);
}

static inline void marca(Self *self, s32 *r) {
    if (info(self)->tipo == 1) {
        *r = 1;
    } else {
        s32 t = info(self)->tipo;

        if (t == 2) {
            *r = t;
        }
    }
}

static inline void solta(Self *self, void *outro) {
    if (self->flags & 0x204) {
        FUN_00188fd0(outro, actor_get_flags(outro) & ~0x200);
    }
}

static inline void prende(void *outro) {
    FUN_00188fd0(outro, actor_get_flags(outro) | 0x200);
}

s32 StandardAction_v6(Self *self, void *outro, u32 ev) {
    s32 r = 0;

    if ((ev & 8) && !(self->flags & 8)) {
        self->flags |= 8;
        r = 1;
    } else if ((ev & 0x10) && !(self->flags & 0x10)) {
        self->flags |= 0x10;
        r = 1;
    } else if ((ev & 0x20) && !(self->flags & 0x20)) {
        self->flags |= 0x20;
        r = 1;
    } else if (ev & 2) {
        solta(self, outro);
        self->flags = (self->flags & 0xFFFFFDBA) | 2;
    } else if (ev & 1) {
        if (!(D_003FAA60 & 0x400)) {
            solta(self, outro);
            self->flags = (self->flags & 0xFFFFFDB9) | 1;
        }
    } else if (ev & 4) {
        if (!(D_003FAA60 & 0x400)) {
            self->flags = (self->flags & 0xFFFFFDBC) | 4;
            prende(outro);
        }
    } else if (ev & 0x200) {
        if (!(D_003FAA60 & 0x400)) {
            self->flags = (self->flags & 0xFFFFFFB8) | 0x200;
            prende(outro);
        }
    } else if (ev & 0x40) {
        if (!(D_003FAA60 & 0x400)) {
            r = 1;
            self->flags = (self->flags & 0xFFFFFDF8) | 0x40;
        }
    } else if (ev & 0x80) {
        self->flags |= 0x80;
    } else if (ev & 0x100) {
        self->flags |= 0x100;
    } else if (ev & 0x400) {
        self->flags |= 0x400;
    } else if (ev & 0x400000) {
        self->flags |= 0x400000;
        marca(self, &r);
    }
    if (r == 1 && info(self)->tipo == r) {
        reinicia(&self->ev);
    } else if (r == 2 && info(self)->tipo == r) {
        reinicia(&self->ev);
    }
    if (r != 0) {
        ((void (*)(void *, void *, s32))VT(self, 0x28)->fn)((char *)self + VT(self, 0x28)->d, outro, r);
    }
    return 0;
}
