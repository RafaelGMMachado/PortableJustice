/* FUN_00335370: indice do quadro com o rotulo dado; 0xFFFF se nao existir. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    const char *name;
    void *list;
} Frame;

typedef struct {
    char pad0[0x50];
    Frame *frames;   /* 0x50 */
    u16 count;       /* 0x54 */
} Movie;

extern s32 lib_strcasecmp(const char *a, const char *b);

u16 FUN_00335370(Movie *self, const char *label)
{
    u16 i;

    for (i = 0; i < self->count; i++) {
        if (self->frames[i].name && lib_strcasecmp(self->frames[i].name, label) == 0) {
            return i;
        }
    }
    return 0xFFFF;
}
