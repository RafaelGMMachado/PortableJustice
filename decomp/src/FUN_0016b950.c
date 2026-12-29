#include "../include/function_names.h"
typedef int s32; typedef unsigned short u16;

typedef struct { char pad[0x10E]; u16 text[0x201]; } Self;

extern s32 FUN_00148758(const u16 *s);
extern void FUN_00148668(u16 *dst, const u16 *src, s32 n);

void HUDMessage_v9(Self *self, const u16 *src)
{
    if (src != 0) {
        if (src[0] == '!') {
            if (src[1] == '"') {
                s32 n = FUN_00148758(src) - 3;
                if (n <= 0) {
                    self->text[0] = 0;
                } else {
                    FUN_00148668(self->text, src + 2, n);
                }
            } else {
                FUN_00148668(self->text, src, 0x200);
            }
        } else {
            FUN_00148668(self->text, src, 0x200);
        }
    }
    self->text[0x200] = 0;
}
