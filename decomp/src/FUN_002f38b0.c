typedef signed short s16; typedef int s32;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, void *); } VEnt;
typedef struct Obj {
    char *vt;
    char pad004[0x488 - 4];
    s32 f488; s32 pad48C; s32 state; s32 pad494[5]; s32 f4A8; s32 pad4AC[7]; s32 f4C8; s32 f4CC;
    char pad4D0[0x59C - 0x4D0];
    char list[1];
} Obj;
extern char D_003E8BD8[];
extern char D_006CCA70[];
extern void FUN_002cc798(Obj *);
extern void FUN_002cc230(Obj *, s32);
extern void FUN_002cae10(Obj *, char *);
extern void FUN_001a5b60(void *, Obj *);

void FUN_002f38b0(Obj *self)
{
    VEnt *e;

    self->state = 0;
    self->f488 = 1;
    self->f4CC = 1;
    self->f4A8 = 1;
    self->f4C8 = 1;
    FUN_002cc798(self);
    FUN_002cc230(self, 1);
    e = (VEnt *)(self->vt + 0x10);
    e->fn((char *)self + e->delta, D_006CCA70);
    FUN_002cae10(self, D_003E8BD8);
    FUN_001a5b60(self->list, self);
}
