#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

struct H__FUN_0025a200
{
    char p[12];
    char *w;
};

typedef struct H__FUN_0025a200 H__FUN_0025a200;

/* Objeto de 4 bytes, preservando o layout do global. */
struct Obj_D_003FB478
{
    s32 value;
};

/* Declarações GP-relative antecipadas. */
asm(".extern D_003FB478, 4");
asm(".extern D_003FB480, 4");

extern s32 D_003FB480;
extern struct Obj_D_003FB478 D_003FB478;

void list_free_all(int **a0);

void FUN_0017c720(struct Obj_D_003FB478 *a0);

void FUN_0017c738(
    struct Obj_D_003FB478 *a0,
    int a1
);

void handle_set(
    H__FUN_0025a200 **a0,
    char *a1
);

void FUN_0022fb70(s32 arg0, s32 arg1)
{
    if (arg1 == 0xFFFF)
    {
        if (arg0 != 0)
        {
            FUN_0017c720(&D_003FB478);

            D_003FB480 = 0;

            handle_set(
                (H__FUN_0025a200 **)&D_003FB480,
                0
            );
        }
        else
        {
            list_free_all((s32 **)&D_003FB480);

            FUN_0017c738(&D_003FB478, 2);
        }
    }
}
