/* Resolve os nomes de rotulo e valida os eventos da linha do tempo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char *name; s32 id; } Label;
typedef struct {
    s32 frame;
    s16 label;
    u8 pad06[4];
    u8 done[5];
    u8 pad0F[0xD];
} Event;
typedef struct {
    u8 pad00[0x34];
    Label *labels;
    Event *events;
    u8 pad3C[1];
    u8 state;
    u8 pad3E[2];
    s32 length;
} Self;

extern char D_003C9830[];

void lib_strcpy(char *dst, const char *src);
s32 FUN_001a3000(const char *name, s32 kind);
f32 FUN_001a3598(Self *self);
void debug_print(s32 level, char *fmt, ...);

static inline void setLabel(Event *e, s32 v) { e->label = v; }

void FUN_00106648(Self *self)
{
    char name[0x80];
    s32 count;

    if (self->labels == 0) {
        return;
    }
    count = 0;
    {
    s32 i;
    for (i = 0; self->labels[i].name != 0; i++) {
        lib_strcpy(name, self->labels[i].name);
        count++;
        self->labels[i].id = FUN_001a3000(name, 0);
    }
    }
    {
    s32 i;
    for (i = 0; self->events[i].frame != 0x7FFFFFFF; i++) {
        if (self->events[i].label >= 0 && self->events[i].label >= count) {
            debug_print(2, D_003C9830, count);
            self->events[i].label = -4;
        }
    }
    }
    if (self->state == 0) {
        {
    s32 i;
    for (i = 0; self->events[i].frame != 0x7FFFFFFF; i++) {
            self->events[i].done[0] = 0;
            self->events[i].done[1] = 0;
            self->events[i].done[2] = 0;
            self->events[i].done[3] = 0;
            self->events[i].done[4] = 0;
        }
    }
    }
    if (self->state < 2) {
        {
    s32 i;
    for (i = 0; self->events[i].frame != 0x7FFFFFFF; i++) {
            setLabel(&self->events[i], self->events[i].label);
            if (self->events[i].label < -2 || self->events[i].label >= count) {
                self->events[i].label = count != 0 ? 0 : -1;
            }
        }
    }
    }
    self->length = (s32)(FUN_001a3598(self) * 60.0f);
}
