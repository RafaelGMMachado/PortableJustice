typedef short s16; typedef int s32;

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, s32); } VEnt;
typedef struct Ctrl { char *vt; } Ctrl;
typedef struct Player {
    char pad0[0x6C];
    void *actor;
    Ctrl *ctrl;
    char pad74[0x44];
} Player;

extern Player D_006C2D60[];
extern s32 FUN_001ccca8(s32);
extern void *FUN_002ca6c8(void *);

void FUN_002cbff8(void *self)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (FUN_001ccca8(i)) {
            Player *p = &D_006C2D60[i];
            void *actor = p->actor;

            if (actor) {
                Ctrl *c = p->ctrl;

                if (FUN_002ca6c8(self) == actor) {
                    VEnt *e = (VEnt *)(c->vt + 0x48);
                    e->fn((char *)c + e->delta, 0);
                }
            }
        }
    }
}
