#include "../include/function_names.h"
typedef short s16;

typedef struct VE { s16 delta; s16 index; void (*fn)(); } VE;
typedef struct Item { int f; char pad4[0x94]; } Item;
typedef struct Obj {
    char pad0[0x534];
    int f534;
    char pad538[0x64C - 0x538];
    VE *vt;
    char pad650[0xBB4 - 0x650];
    int fBB4;
    unsigned char fBB8;
    unsigned char fBB9;
    char padBBA[0xBBC - 0xBBA];
    char fBBC[0x20];
    char padBDC[0xC04 - 0xBDC];
    Item items[3];
    char padDCC[0xDE8 - 0xC04 - 3 * 0x98];
    int fDE8;
} Obj;
typedef struct Mgr { VE *vt; } Mgr;

extern struct { int n; } D_003F7E00;
extern unsigned char D_003FACDC;
extern Mgr *D_003F81D0;
extern char D_003F7AB8[];
extern void string_manager_create(void);
extern void FUN_0016ba20(Obj *, int);
extern void FUN_0016ba78(Obj *, float);

static inline Mgr *getMgr(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

int HUDPauseMessage_v7(Obj *self, unsigned int state)
{
    int i;

    if (state >= 5)
        return 0;
    self->f534 = state;
    for (i = 0; i < 3; i++)
        self->items[i].f = 0;
    switch (state) {
    case 2:
        FUN_0016ba20(self, 0x50);
        FUN_0016ba78(self, 5.0f);
        self->fDE8 = 0;
        break;
    case 3:
        self->fDE8 = 1;
        FUN_0016ba78(self, -1.0f);
        break;
    case 4:
        self->fDE8 = 1;
        FUN_0016ba78(self, -1.0f);
        ((void (*)(void *, int))self->vt[15].fn)((char *)self + self->vt[15].delta, 1);
        break;
    case 1:
    default:
        self->fDE8 = 1;
        self->fBB4 = D_003F7E00.n;
        self->fBB8 = D_003FACDC;
        self->fBB9 = 0;
        {
            Mgr *m = getMgr();
            VE *e = &m->vt[4];
            ((void (*)(void *, char *, char *, int, int))e->fn)((char *)m + e->delta, D_003F7AB8, self->fBBC, 0x20, 0);
        }
        break;
    }
    return 1;
}
