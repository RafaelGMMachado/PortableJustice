#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Action {
    /* 0x00 */ s32 type;
    char pad04[0x68];
    /* 0x6C */ struct Action *next;
} Action;

typedef struct {
    /* 0x00 */ char *label;
    /* 0x04 */ Action *actions;
} Frame;

typedef struct {
    char pad00[0x50];
    /* 0x50 */ Frame *frames;
    char pad54[4];
    /* 0x58 */ u16 frame;
} Movie;
extern void FUN_0017c808(void *p);
extern void *FUN_0017c7a0(s32 size);
extern u32 lib_strlen(const char *s);
extern void lib_strcpy(char *dst, const char *src);

static inline void setLabel(char **p, const char *s)
{
    *p = FUN_0017c7a0(lib_strlen(s) + 1);
}

void FUN_00335018(Movie *self, const char *label)
{
        if (self->frames[self->frame].label) {
        FUN_0017c808(self->frames[self->frame].label);
        self->frames[self->frame].label = 0;
    }
    setLabel(&self->frames[self->frame].label, label);
    lib_strcpy(self->frames[self->frame].label, label);
}
