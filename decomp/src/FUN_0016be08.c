#include "../include/function_names.h"
typedef struct Handle {
    void *p;
} Handle;

extern char D_003B6580[];
extern void HUDMessage_construct(void *);
extern void handle_set(Handle *, void *);
extern void FUN_0016b870(void *, int, int, int);

typedef struct Obj {
    char pad0[0x518];
    float f518;
    char pad51C[0x64C - 0x51C];
    char *vt;
    int f650;
    unsigned char f654;
    char pad655[0x758 - 0x655];
    int f758;
    int f75C;
    int f760;
    unsigned int f764;
    unsigned char f768;
    char pad769[0x7A8 - 0x769];
    int f7A8;
    Handle h7AC;
    int f7B0;
} Obj;

static inline void HandleInit(Handle *h, void *src)
{
    h->p = 0;
    handle_set(h, src);
}

static inline unsigned int Color(int r, int g, int b, float a)
{
    return r | (g << 8) | (b << 16) | ((int)a << 24);
}

Obj *HUDCounterMessage_construct(Obj *self)
{
    HUDMessage_construct(self);
    self->vt = D_003B6580;
    self->f650 = 0;
    self->f758 = 0;
    self->f75C = 0;
    self->f760 = 0;
    self->f7A8 = 0;
    HandleInit(&self->h7AC, 0);
    self->f7B0 = 0;
    self->f654 = 0;
    FUN_0016b870(self, 0x43, 0x5B, 0x66);
    self->f764 = Color(0x5D, 0x5C, 0x1C, self->f518);
    self->f768 = 0;
    return self;
}
