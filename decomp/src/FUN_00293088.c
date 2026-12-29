#include "../include/function_names.h"
typedef signed char s8; typedef int s32; typedef float f32;
typedef struct T { void *a; char pad[16]; void *b; } T;
extern s8 D_003E47B8[];
extern s8 D_003E47E0[];
void *lump_get_entry(void *, void *, s32);
void FUN_001a43f8(void *, void *, f32);
void FUN_001a4038(void *);
void RapidFireEffect_v5(T *arg0) {
    FUN_001a43f8(lump_get_entry(D_003E47B8, D_003E47E0, 1), arg0->a, 1.0f);
    FUN_001a4038(arg0->b);
}
