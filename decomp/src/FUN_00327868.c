#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ s32 unk00;
    char pad04[0x28];
    /* 0x2C */ void *actions;
} Event;

typedef struct {
    char pad00[0x40];
    /* 0x40 */ void *actions;
    char pad44[0xC];
    /* 0x50 */ s64 mouse;
    /* 0x58 */ s64 lastMouse;
    /* 0x60 */ s32 state;
    /* 0x64 */ s32 drawState;
    /* 0x68 */ s32 lastState;
} Button;

asm(".extern D_003FBFC0, 4");
extern s32 D_003FBFC0;
extern Event D_006D1878;
extern Event *FUN_00326948(Event *e);
extern void FUN_00327840(void);
extern s32 lib_atexit(void (*fn)(void));
extern void *FUN_00327810(Button *self, s32 key);

Event *FButton_v23(Button *self, s32 key)
{
    if (!D_003FBFC0) {
        FUN_00326948(&D_006D1878);
        D_003FBFC0 = 1;
        lib_atexit(FUN_00327840);
    }
    D_006D1878.unk00 = 0;
    D_006D1878.actions = 0;
    self->lastState = self->state;
    self->lastMouse = self->mouse;
    if (!key)
        self->drawState = 1;
    else if (self->actions)
        D_006D1878.actions = FUN_00327810(self, key);
    if (D_006D1878.actions)
        return &D_006D1878;
    asm("");
    return 0;
}
