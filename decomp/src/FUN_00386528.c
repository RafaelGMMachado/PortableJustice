typedef int s32;

typedef struct Obj {
    char pad0[4];
    s32 slot[22];
} Obj;

void FUN_00386528(Obj *self) {
    s32 i;

    for (i = 0; i < 22; i++) {
        self->slot[i] = -1;
    }
}
