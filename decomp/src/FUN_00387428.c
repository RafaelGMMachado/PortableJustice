#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 m[12]; } Mat;
typedef struct { f32 x, y, z; } V3;

typedef struct Handle {
    void *ref;
} Handle;

typedef struct Obj {
    char *vt;               /* 0x00 */
    Handle h;               /* 0x04 */
    s32 f8;
    s32 fC;
    Mat a;                  /* 0x10 */
    s32 f40;
    s32 f44;
    s32 f48;
    Mat b;                  /* 0x4C */
    V3 c;                   /* 0x7C */
} Obj;

extern char D_003C3620[];
extern void IMaster_construct_003881a0(Obj *self, Obj *src);
extern void *handle_target(Handle *h);
extern void handle_set(Handle *h, void *obj);

Obj *StandardMaster_construct_00387428(Obj *self, Obj *src)
{
    {
    Handle *h = &self->h;

    IMaster_construct_003881a0(self, src); /* copia da base: src repassado em a1 */
    h->ref = 0;
    self->vt = D_003C3620;
    handle_set(h, handle_target(&src->h));
    }
    self->f8 = src->f8;
    self->fC = src->fC;
    self->a = src->a;
    self->f40 = src->f40;
    self->f44 = src->f44;
    self->f48 = src->f48;
    self->b = src->b;
    self->c = src->c;
    return self;
}
