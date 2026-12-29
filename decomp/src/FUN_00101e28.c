/* Comando de script: toca uma animacao num objeto (com ou sem indice). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { char s[0x104]; } __attribute__((aligned(16))) Name;
typedef struct Vm Vm;
typedef struct Args { s32 x0; s32 obj; s32 anim; s32 index; } Args;
typedef struct Actor { char pad[0x60]; char anim[4]; } Actor;

extern char D_003F6D28[];

extern void FUN_0019d198(Name *out, Vm *vm, s32 id);
extern char *FUN_0019d240(Name *n);
extern char *FUN_0019d248(Name *n);
extern Actor *FUN_00184158(char *name);
extern void FUN_00106570(void *anim);
extern char *FUN_001889d8(Actor *a, char *name, s32 i);
extern void *lump_get_entry(char *group, char *name, s32 warn);
extern void FUN_001068b8(void *anim, void *def, s32 flags, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void FUN_00106dc0(void *anim);
extern void FUN_00108588(void *anim, s32 n);
extern void FUN_00106a88(f32 blend, void *anim, void *def, s32 index);

s32 script_startPropAnim(Vm *vm, Args *args) {
    Name obj;
    Name anim;
    Actor *a;

    FUN_0019d198(&obj, vm, args->obj);
    a = FUN_00184158(FUN_0019d240(&obj));
    FUN_0019d198(&anim, vm, args->anim);
    if (args->index == -1) {
        char *group;
        void *ctl = a->anim;

        FUN_00106570(ctl);
        group = FUN_001889d8(a, D_003F6D28, 0);
        FUN_001068b8(ctl, lump_get_entry(group, FUN_0019d248(&anim), 1), 6, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        FUN_00106dc0(ctl);
        FUN_00108588(ctl, -1);
    } else {
        char *group = FUN_001889d8(a, D_003F6D28, 0);
        void *ctl = a->anim;

        FUN_00106a88(0.3f, ctl, lump_get_entry(group, FUN_0019d248(&anim), 1), args->index);
    }
    return 0;
}
