#include "../include/common.h"

typedef struct {
    char pad00[0x54];
    /* 0x54 */ u16 frameCount;
    char pad56[4];
    /* 0x5A */ u16 nextFrame;
    char pad5C[4];
    /* 0x60 */ s32 jump;
    char pad64[0xC];
    /* 0x70 */ s64 state;
    char pad78[0x38];
    /* 0xB0 */ s32 playing;
} Movie;

extern void FUN_00332028(Movie *self, u16 frame);

void FUN_00332348(Movie *self, u16 frame, s32 play)
{
    if (self) {
        if (frame >= self->frameCount)
            frame = self->frameCount - 1;
        self->nextFrame = frame;
        FUN_00332028(self, frame);
        self->jump = 1;
        self->state = 3;
        if (play)
            self->playing = 1;
        else
            self->playing = 0;
    }
}
