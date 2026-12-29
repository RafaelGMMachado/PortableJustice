#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ f32 *x;
    /* 0x04 */ f32 *y;
    /* 0x08 */ f32 *xscale;
    /* 0x0C */ f32 *yscale;
    /* 0x10 */ f32 *alpha;
    /* 0x14 */ f32 *rotation;
    /* 0x18 */ char *name;
} Props;

typedef struct {
    char pad00[0x94];
    /* 0x94 */ Props *props;
    char pad98[0x1C];
    /* 0xB4 */ s32 visible;
} Movie;

extern void *FUN_0017c778(s32 size);
extern void *FUN_0017c7a0(s32 size);
extern Props *FUN_0033b0d0(void *mem);
extern s32 lib_atoi(const char *s);
extern f32 lib_atoff(const char *s);
extern u32 lib_strlen(const char *s);
extern void lib_strcpy(char *dst, const char *src);

/* SetProperty do Flash (números do SWF 4). */
void flash_set_property(Movie *self, u32 prop, const char *value)
{
    f32 v;

    if (prop == 7) {
        self->visible = lib_atoi(value) != 0;
        return;
    }
    if (!self->props)
        self->props = FUN_0033b0d0(FUN_0017c778(sizeof(Props)));
    switch (prop) {
    case 0: {
        Props *p = self->props;

        if (!p->x)
            p->x = FUN_0017c778(sizeof(f32));
        v = lib_atoff(value);
        *self->props->x = v;
        break;
    }
    case 1: {
        Props *p = self->props;

        if (!p->y)
            p->y = FUN_0017c778(sizeof(f32));
        v = lib_atoff(value);
        *self->props->y = v;
        break;
    }
    case 2: {
        Props *p = self->props;

        if (!p->xscale)
            p->xscale = FUN_0017c778(sizeof(f32));
        v = lib_atoff(value) / 100.0f;
        *self->props->xscale = v;
        break;
    }
    case 3: {
        Props *p = self->props;

        if (!p->yscale)
            p->yscale = FUN_0017c778(sizeof(f32));
        v = lib_atoff(value) / 100.0f;
        *self->props->yscale = v;
        break;
    }
    case 6: {
        Props *p = self->props;

        if (!p->alpha)
            p->alpha = FUN_0017c778(sizeof(f32));
        v = lib_atoff(value) / 100.0f;
        *self->props->alpha = v;
        break;
    }
    case 10: {
        Props *p = self->props;

        if (!p->rotation)
            p->rotation = FUN_0017c778(sizeof(f32));
        v = lib_atoff(value);
        *self->props->rotation = v;
        break;
    }
    case 13: {
        Props *p = self->props;

        if (!p->name) {
            p->name = FUN_0017c7a0(lib_strlen(value) + 1);
            lib_strcpy(self->props->name, value);
        }
        break;
    }
    }
}
