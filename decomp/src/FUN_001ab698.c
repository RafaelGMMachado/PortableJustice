#include "../include/function_names.h"
#include "../include/common.h"


typedef struct VEntry {
    s16 delta;
    s16 pad;
    f32 (*fn)(void *self, u16 *a, u16 *b, u16 *c);
} VEntry;

typedef struct Text {
    VEntry *vtbl;
} Text;

extern Text *D_003F7540;
extern char *D_003A9DE8[];
extern char *D_003A6400[];
extern s64 D_003F8260[];

void gads_manager_create(void);
void string_key_make(u16 *dst, char *src);
void lib_memset(void *dst, s32 c, s32 n);
void lib_strcat(char *dst, char *src);
f32 FUN_001ac7d0(void *self, void *font, u8 slot, char *text);

static inline Text *text(void)
{
    if (D_003F7540 == 0) {
        gads_manager_create();
    }
    return D_003F7540;
}

static inline f32 width(char *a, char *b, char *c)
{
    u16 wa[8];
    u16 wb[8];
    u16 wc[8];
    Text *t = text();
    VEntry *e = &t->vtbl[10];
    void *obj = (char *)t + e->delta;

    string_key_make(wa, a);
    string_key_make(wb, b);
    string_key_make(wc, c);
    return e->fn(obj, wa, wb, wc);
}

static inline f32 slotWidth(void *self, void *font, s32 i, char *b)
{
    char buf[32];

    lib_memset(buf, 0, sizeof(buf));
    *(s64 *)buf = D_003F8260[0];
    lib_strcat(buf, D_003A6400[i]);
    lib_strcat(buf, b);
    return FUN_001ac7d0(self, font, i, buf);
}

f32 FUN_001ab698(void *self, char *a, char *b, void *font, s32 idx)
{
    char *suffix = D_003A9DE8[idx];
    f32 r;

    r = width(a, b, suffix);
    if (idx > 0) {
        f32 sum = 0.0f;
        s32 i;
        for (i = 2; i < 8; i++) {
            sum += slotWidth(self, font, i, b);
        }
        if (sum < 0.0f) {
            r += sum;
        }
    }
    if (r < 2.0f) {
        r = 2.0f;
    }
    return r;
}
