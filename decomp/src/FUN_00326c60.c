#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad00[0x10];
    /* 0x10 */ char *text;
} Font;

extern void FUN_0017c808(void *p);
extern void *FUN_0017c7a0(s32 size);
extern u32 lib_strlen(const char *s);
extern void lib_strcpy(char *dst, const char *src);

void FUN_00326c60(Font *self, const char *s)
{
    if (self->text) {
        FUN_0017c808(self->text);
        self->text = 0;
    }
    if (s && *s) {
        self->text = FUN_0017c7a0(lib_strlen(s) + 1);
        lib_strcpy(self->text, s);
    }
}
