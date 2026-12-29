#include "../include/function_names.h"
typedef int s32; typedef unsigned short u16; typedef char s8;

struct VEnt { short delta; short index; u16 *(*fn)(void *, const s8 *, s32); };
struct G { struct VEnt *vt; };
typedef struct { char pad[0x650]; s8 name[0x100]; s8 end; s8 pad751; u16 text[1]; } Self;

extern struct G *D_003F81D0;
extern const s8 D_003CFAD8[];
extern const s8 D_003CF9B0[];
extern const u16 D_003F7AB0[];
extern void string_manager_create(void);
extern void debug_print(s32 type, const s8 *msg, ...);
extern void lib_strncpy(s8 *dst, const s8 *src, s32 n);
extern void FUN_00148600(u16 *dst, const u16 *src);
extern void FUN_001485d0(u16 *dst, const u16 *src);

static inline u16 *lookup(const s8 *key)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0->vt[3].fn((char *)D_003F81D0 + D_003F81D0->vt[3].delta, key, 0);
}

void FUN_0016c948(Self *self, const s8 *key)
{
    u16 *s;

    if (key == 0 || *key == 0) {
        debug_print(0x1000, D_003CFAD8);
        self->name[0] = 0;
        self->text[0] = 0;
        return;
    }
    lib_strncpy(self->name, key, 0x100);
    self->end = 0;
    s = lookup(key);
    if (s == 0) {
        debug_print(0x800, D_003CF9B0, key);
        FUN_00148600(self->text, D_003F7AB0);
        return;
    }
    FUN_001485d0(self->text, s);
}
