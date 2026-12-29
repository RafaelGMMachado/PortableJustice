#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Entry {
    void *id;
    u8 f4;
    u8 f5;
    u8 pad6[2];
    u16 title[0x24];
    s32 f50;
    char path[0x40];
    s32 f94;
} Entry;

typedef struct Queue {
    u8 pad0[0xBB4];
    Entry e[3];
    u8 padD7C[0x68];
    s32 count;
} Queue;

typedef struct VE { s16 d; s16 pad; void *(*f)(void *, void *, s32); } VE;
typedef struct Loc { char *vt; } Loc;

extern Loc *D_003F81D0;
extern void string_manager_create(void);
extern s32 FUN_00164d40(void *);
extern void FUN_00148668(u16 *, void *, s32);
extern void lib_strncpy(char *, char *, s32);

static inline Loc *loc(void) {
    if (!D_003F81D0) {
        string_manager_create();
    }
    return D_003F81D0;
}

static inline void *locText(Loc *l, void *key) {
    VE *e = (VE *)(l->vt + 0x18);
    return e->f((char *)l + e->d, key, 0);
}

s32 FUN_0016ca28(Queue *self, void *id, void *title, s32 a3, char *path) {
    s32 n = self->count;
    s32 i;

    if (n == 3) {
        return -1;
    }
    self->count = n + 1;
    i = n;
    self->e[n].id = id;
    self->e[n].f4 = FUN_00164d40(id);
    self->e[n].f5 = 0;
    if (title) {
        FUN_00148668(self->e[n].title, locText(loc(), title), 0x1F);
    } else {
        self->e[n].title[0] = 0;
    }
    self->e[i].f50 = a3;
    self->e[i].f94 = 0;
    if (path) {
        lib_strncpy(self->e[i].path, path, 0x3F);
        self->e[i].path[0x3F] = 0;
    } else {
        self->e[i].path[0] = 0;
    }
    return n;
}
