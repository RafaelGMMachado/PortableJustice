#include "../include/function_names.h"
typedef short s16;

typedef struct VE { s16 delta; s16 index; void *(*fn)(); } VE;
typedef struct Obj Obj;
typedef struct Item {
    int mask;
    char pad4[0x50 - 4];
    void (*fn)(Obj *, struct Item *);
    char pad54[0x98 - 0x54];
} Item;
struct Obj {
    char pad0[0x524];
    float f524;
    char pad528[0x640 - 0x528];
    int f640;
    char pad644[0x64C - 0x644];
    VE *vt;
    char pad650[0xBB4 - 0x650];
    Item items[3];
    int fD7C;
    char padD80[0xDE0 - 0xD80];
    int fDE0;
    int fDE4;
    int fDE8;
};
typedef struct State { char pad0[0x1C]; int f1C; } State;
typedef struct Sink { VE *vt; } Sink;

extern State *D_003F7AE0;
extern int D_003F736C;
extern int D_003F72B4;
extern char D_003F7E90;
extern int D_003F786C;
extern int D_003F7874;
extern char D_003F7890;
extern int D_003F85F8;
extern char D_003CFB30[];

extern void HUDMessage_v10(Obj *);
extern void FUN_0016ba78(Obj *, float);
extern void debug_print(int, const char *, ...);
extern char player_pad_index(int);
extern int FUN_0016b5c0(int, int, int);
extern int FUN_0016ccd8(Obj *, int);
extern char *FUN_0016cd10(Obj *, int);
extern void *level_script_get(void);
extern Sink *FUN_00380ef8(void *);
extern void FUN_0016bcd8(Obj *, int);

void HUDPauseMessage_v10(Obj *self)
{
    int i;
    int j;

    HUDMessage_v10(self);
    if ((int)(__SIZE_TYPE__)self->vt[6].fn((char *)self + self->vt[6].delta) == 1 && D_003F7AE0->f1C == 1) {
        debug_print(2, D_003CFB30, D_003F736C);
        FUN_0016ba78(self, 0.0f);
        return;
    }
    if (self->f524 != 0.0f && self->f640 == 0 && self->fDE8 != 0 && D_003F72B4 == 0) {
        D_003F7E90 = D_003F786C = 1;
    }
    if (self->fD7C++ >= 0x1E && self->f640 != 1) {
        for (j = 0; j < D_003F85F8; j++) {
            if (self->fDE0 == -1 || player_pad_index(j) == self->fDE0) {
                for (i = 0; i < self->fDE4; i++) {
                    if (FUN_0016b5c0(j, self->items[i].mask, 1)) {
                        if (FUN_0016ccd8(self, i))
                            ((Item *)(i * sizeof(Item) + (__SIZE_TYPE__)self->items))->fn(self, &self->items[i]);
                        if (FUN_0016cd10(self, i)) {
                            Sink *s = FUN_00380ef8(level_script_get());
                            VE *e = &s->vt[4];
                            ((void (*)(void *, char *))e->fn)((char *)s + e->delta, FUN_0016cd10(self, i));
                        }
                        FUN_0016ba78(self, 0.8f);
                        FUN_0016bcd8(self, 1);
                        if (self->fDE8 != 0) {
                            D_003F7874 = 0;
                            D_003F786C = 0;
                            D_003F7E90 = 0;
                            D_003F7890 = 0;
                        }
                        break;
                    }
                }
            }
        }
    }
}
