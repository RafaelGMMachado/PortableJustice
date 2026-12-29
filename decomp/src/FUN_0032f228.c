#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Font {
    void *data;
    char pad4[0x20];
    char name[0x24];
    struct Font *next;
} Font;

extern s32 lib_strcmp(const char *, const char *); /* strcmp */

void *FUN_0032f228(Font **list, const char *name) {
    Font *f;

    for (f = *list; f != 0; f = f->next) {
        if (lib_strcmp(f->name, name) == 0) {
            return f->data;
        }
    }
    return 0;
}
