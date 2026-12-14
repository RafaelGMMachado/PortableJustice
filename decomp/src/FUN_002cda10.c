typedef struct {
    char pad_000[0x504];
    int state;
    char pad_508[0x514 - 0x508];
    int arg;
} Obj;

extern void FUN_002cdb68(Obj *self, int arg);
extern void FUN_002ce098(Obj *self);
extern void FUN_002d1d18(Obj *self, int arg, int flag);
extern void FUN_002ce260(Obj *self);
extern void FUN_002d45a0(Obj *self);
extern void FUN_002d6928(Obj *self);
extern void FUN_002d6830(Obj *self);

void FUN_002cda10(Obj *self)
{
    switch (self->state) {
    case 0:
        FUN_002cdb68(self, 0);
        break;
    case 1:
        FUN_002ce098(self);
        break;
    case 9:
        FUN_002d1d18(self, self->arg, 1);
        break;
    case 3:
        FUN_002ce260(self);
        break;
    case 10:
        FUN_002d45a0(self);
        break;
    case 12:
        FUN_002d6928(self);
        break;
    case 11:
        FUN_002d6830(self);
        break;
    }
}
