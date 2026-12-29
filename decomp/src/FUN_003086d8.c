#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct Owner { u8 pad[0x59]; u8 f59; u8 pad5a[0x416]; void *handle; } Owner;
typedef struct Self { Owner *owner; } Self;
typedef struct Handle { void *p; u8 pad[0xC]; } Handle;
void *handle_target(void *);
void handle_set(void *, void *);
void list_free_all(void *);

void GuardianIdleState_v3(Self *self) {
    Handle h;
    Owner *o;
    h.p = 0;
    handle_set(&h, handle_target(&self->owner->handle));
    list_free_all(&h);
    o = self->owner;
    if (o->handle != 0)
        o->f59 = 3;
}
