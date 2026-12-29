typedef unsigned int u32; typedef int s32;

typedef struct { s32 a, b, c; } Elem;
typedef struct { Elem *data; u32 count; } List;

s32 FUN_00386768(List *self, u32 i) {
    if (i >= self->count) {
        return 0;
    }
    for (; i < self->count - 1; i++) {
        self->data[i] = self->data[i + 1];
    }
    self->count--;
    return 1;
}
