#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Entry {
    void *id;
    u8 f4;
    u8 f5;
    u8 pad6[2];
    u16 title[0x24];
    s32 f50;
    char path[0x40];
    s32 f94;
} Entry;

typedef struct Queue {
    u8 pad0[0xBB4];
    Entry e[3];
    u8 padD7C[0x68];
    s32 count;
} Queue;

s32 hud_queue_remove(Queue *self, s32 i) {
    if (i < 0 || i >= self->count) {
        return 0;
    }
    for (; i < self->count - 1; i++) {
        self->e[i] = *(self->e + i + 1);
    }
    self->count--;
    return 1;
}
