#include "../include/common.h"

asm(".extern D_003FA120, 4");
asm(".extern D_003FA130, 8");
asm(".extern D_003FA138, 8");

typedef struct Sub32e748 {
    char pad0[0x56];
    u16 unk56;
} Sub32e748;

typedef struct Obj32e748 {
    char pad0[8];
    Sub32e748 *unk8;
    char padC[0x24];
    s64 pos;
    char pad38[0x38];
    s64 tagEnd;
} Obj32e748;

extern s32 D_003FA120;
extern s64 D_003FA130;
extern s64 D_003FA138;

extern s32 FUN_0032a9b0(Obj32e748 *);
extern void FUN_003352d0(Sub32e748 *, u16);
extern void FUN_00335160(Sub32e748 *);
extern void FUN_0032afc0(Obj32e748 *);
extern void FUN_0032afd0(Obj32e748 *, u16, s64);
extern void FUN_0032afd8(Obj32e748 *);
extern void FUN_0032b008(Obj32e748 *);
extern void FUN_0032b140(Obj32e748 *);
extern void FUN_0032b360(Obj32e748 *);
extern void FUN_0032b418(Obj32e748 *);
extern void FUN_0032b4a0(Obj32e748 *);
extern void FUN_0032ca40(Obj32e748 *);
extern void FUN_0032b4a8(Obj32e748 *);
extern void FUN_0032b4b8(Obj32e748 *);
extern void FUN_0032bef8(Obj32e748 *, s32);
extern void FUN_0032c030(Obj32e748 *);
extern void FUN_0032c050(Obj32e748 *);
extern void FUN_0032c070(Obj32e748 *);
extern void FUN_0032c078(Obj32e748 *);
extern void FUN_0032c080(Obj32e748 *);
extern void FUN_0032c088(Obj32e748 *);
extern void FUN_0032c090(Obj32e748 *);
extern void FUN_0032c190(Obj32e748 *);
extern void FUN_0032c368(Obj32e748 *);
extern void FUN_0032c430(Obj32e748 *);
extern void FUN_0032d410(Obj32e748 *);
extern void FUN_0032ce70(Obj32e748 *, s32);
extern void FUN_0032e2d0(Obj32e748 *);
extern void FUN_0032d000(Obj32e748 *);
extern void FUN_0032e2d8(Obj32e748 *);
extern void FUN_0032e2e0(Obj32e748 *);
extern void FUN_0032e300(Obj32e748 *, s32);
extern void FUN_0032e3c8(Obj32e748 *);
extern void FUN_0032e4f0(Obj32e748 *);
extern void FUN_0032e650(Obj32e748 *);
extern void FUN_0032e590(Obj32e748 *);
extern void FUN_0032e5e8(Obj32e748 *);
extern void FUN_0032c098(Obj32e748 *);
extern void FUN_0032e720(Obj32e748 *, s32);

/* Laço de tags do SWF: lê tag por tag até a End (0). Os números dos casos são os códigos de tag. */
void FUN_0032e748(Obj32e748 *self) {
    u16 frame = 0;
    s32 done = 0;

    do {
        s32 tag = FUN_0032a9b0(self);
        s64 end = self->tagEnd;

        switch (tag) {
        case 0:
            FUN_0032afc0(self);
            D_003FA120 = 0;
            D_003FA138 = 0;
            done = 1;
            break;
        case 1:
            FUN_0032afd0(self, frame, end);
            if (D_003FA120) {
                D_003FA138++;
            } else {
                D_003FA130++;
            }
            FUN_003352d0(self->unk8, ++frame);
            self->unk8->unk56++;
            break;
        case 3:
            FUN_0032afd8(self);
            break;
        case 4:
            FUN_0032b008(self);
            break;
        case 26:
            FUN_0032b140(self);
            break;
        case 5:
            FUN_0032b360(self);
            break;
        case 28:
            FUN_0032b418(self);
            break;
        case 9:
            FUN_0032b4a0(self);
            break;
        case 12:
            FUN_0032ca40(self);
            break;
        case 15:
            FUN_0032b4a8(self);
            break;
        case 24:
            FUN_0032b4b8(self);
            break;
        case 2:
            FUN_0032bef8(self, 0);
            break;
        case 22:
            FUN_0032c030(self);
            break;
        case 32:
            FUN_0032c050(self);
            break;
        case 6:
            FUN_0032c070(self);
            break;
        case 21:
            FUN_0032c078(self);
            break;
        case 35:
            FUN_0032c080(self);
            break;
        case 20:
            FUN_0032c088(self);
            break;
        case 36:
            FUN_0032c090(self);
            break;
        case 8:
            FUN_0032c190(self);
            break;
        case 7:
            FUN_0032c368(self);
            break;
        case 34:
            FUN_0032c430(self);
            break;
        case 46:
            FUN_0032d410(self);
            break;
        case 11:
            FUN_0032ce70(self, 0);
            break;
        case 33:
            FUN_0032ce70(self, 1);
            break;
        case 14:
            FUN_0032e2d0(self);
            break;
        case 37:
            FUN_0032d000(self);
            break;
        case 17:
            FUN_0032e2d8(self);
            break;
        case 18:
            FUN_0032e2e0(self);
            break;
        case 45:
            FUN_0032e300(self, 1);
            break;
        case 19:
            FUN_0032e3c8(self);
            break;
        case 23:
            FUN_0032e4f0(self);
            break;
        case 39: {
            Sub32e748 *save;

            D_003FA120 = 1;
            /* *& mantém a leitura depois do store do global, como no original */
            save = *&self->unk8;
            FUN_0032e650(self);
            self->unk8 = save;
            D_003FA120 = 0;
            break;
        }
        case 40:
            FUN_0032e590(self);
            break;
        case 43:
            FUN_0032e5e8(self);
            break;
        case 49:
            FUN_0032c098(self);
            break;
        case 10:
        case 13:
        case 48:
            break;
        default:
            FUN_0032e720(self, tag);
            break;
        }
        self->pos = end;
    } while (!done);
    while (!done) {
    }
    FUN_00335160(self->unk8);
}
