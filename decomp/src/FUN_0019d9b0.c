#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Item19d9b0 {
    char data[0x104];
} Item19d9b0;

typedef struct Cache19d9b0 {
    s32 hash[32];
    Item19d9b0 items[32];
    u32 count;
} Cache19d9b0;

extern char D_003D2B70[];
extern char D_003D2BA8[];
extern char D_003D2C00[];
extern char D_003A4D10[];
extern Item19d9b0 D_003FB030;

extern u32 lib_strlen(const char *);
extern s32 FUN_0019dc38(Cache19d9b0 *, const char *, u32);
extern void debug_print(s32, const char *, ...);
extern void *lump_get_entry(const char *, const char *, s32);
extern void FUN_0019c7b8(Item19d9b0 *, void *, const char *);
extern const char *FUN_0019dcf8(void);
extern void FUN_0019c868(Item19d9b0 *, const char *);

Item19d9b0 *FUN_0019d9b0(Cache19d9b0 *self, const char *name, const char *file) {
    u32 i = 0;

    if (name != 0 && file != 0 && self->count < 32) {
        s32 hash = FUN_0019dc38(self, name, lib_strlen(name));

        while (i < self->count && hash != self->hash[i]) {
            i++;
        }
        if (i == self->count) {
            void *data;
            Item19d9b0 *item;

            debug_print(4, D_003D2B70, name, file);
            self->hash[i] = hash;
            data = lump_get_entry(file, name, 1);
            if (data == 0) {
                debug_print(4, D_003D2BA8, file, name);
            }
            item = &self->items[i];
            FUN_0019c7b8(item, data, name);
            FUN_0019c868(item, FUN_0019dcf8());
            FUN_0019c868(item, D_003A4D10);
            self->count++;
        } else {
            debug_print(4, D_003D2C00, name, file);
        }
    }
    if (i < self->count) {
        return &self->items[i];
    }
    return &D_003FB030;
}
