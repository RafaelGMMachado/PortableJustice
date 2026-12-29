typedef int s32;
typedef struct Obj {
    char pad0[0x504];
    s32 state, prev;
    char pad50c[4];
    s32 count;
    s32 f514;
} Obj;
extern char D_003E71D0[];
extern void FUN_002cae10(Obj *, char *);
extern void FUN_002caaf0(Obj *, s32);
extern void FUN_002cdbd0(Obj *, s32);
extern void FUN_002d3f90(Obj *, s32);

void FUN_002cdad8(Obj *self, s32 flag)
{
    FUN_002cae10(self, D_003E71D0);
    FUN_002caaf0(self, 3);
    self->prev = self->state;
    self->state = 0;
    self->f514 = 0;
    if (flag && self->count < 4) {
        FUN_002cdbd0(self, 1);
        FUN_002d3f90(self, 2);
    } else {
        FUN_002cdbd0(self, 2);
    }
}
