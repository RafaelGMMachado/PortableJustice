#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node { char *str; struct Node *next; } Node;

typedef struct {
    char pad00[0x54];
    /* 0x54 */ u16 frameCount;
    char pad56[2];
    /* 0x58 */ u16 frame;
    /* 0x5A */ u16 nextFrame;
    char pad5C[4];
    /* 0x60 */ s32 jump;
    char pad64[0xC];
    /* 0x70 */ s64 state;
    char pad78[0x38];
    /* 0xB0 */ s32 playing;
    char padB4[4];
    /* 0xB8 */ Node *stack;
} Movie;

extern char *FUN_0033f840(Node **stack, char *buf);
extern u16 FUN_00335370(Movie *self, const char *label);
extern s32 lib_atoi(const char *s);
extern void FUN_00332028(Movie *self, u16 frame);
extern void debug_print(s32 level, const char *fmt, ...);
extern const u8 D_003F5A81[];
extern const char D_003ED9A0[];

void FUN_003321a0(Movie *self, u8 stop)
{
    char buf[0x80];
    char *s, *p;
    s32 label, n;

    s = FUN_0033f840(&self->stack, buf);
    label = 0;
    for (p = s; *p; p++) {
        if (!(D_003F5A81[*p] & 4)) {
            label = 1;
            break;
        }
    }
    if (label) {
        self->nextFrame = FUN_00335370(self, s);
        if (self->nextFrame == 0xFFFF) {
            debug_print(0x40000, D_003ED9A0, s);
            self->nextFrame = self->frame;
            self->jump = 0;
            return;
        }
    } else {
        n = lib_atoi(s);
        if (n >= self->frameCount)
            self->nextFrame = self->frameCount - 1;
        else if (n < 0)
            self->nextFrame = 0;
        else
            self->nextFrame = n - 1;
    }
    FUN_00332028(self, self->nextFrame);
    self->jump = 1;
    self->frame = self->nextFrame;
    if (stop == 0)
        self->playing = 1;
    else if (stop == 1)
        self->playing = 0;
    self->state |= 3;
}
