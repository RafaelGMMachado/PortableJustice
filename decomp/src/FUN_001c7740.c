#include "../include/function_names.h"
#include "../include/common.h"

extern s64 actor_get_flags(void *);

s32 Player_v43(void *a, void *b) {
    s32 r;
    if (b != a) {
        s64 m = actor_get_flags(b);
        if (!(m & ((actor_get_flags(a) & ((s64)0xF000 << 21)) | ((s64)0xC000 << 19)))) {
            s64 f = actor_get_flags(b);
            r = 1;
            if (f & 0x800000) r = 0;
            return r;
        }
    }
    return 0;
}
