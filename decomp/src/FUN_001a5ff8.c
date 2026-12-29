#include "../include/function_names.h"
asm(".extern D_003F8054, 1");
asm(".extern D_003FAC48, 4");
extern signed char D_003F8054;
extern int D_003F786C;
extern char D_003F7E90;
extern int D_003FAC48;
extern void FUN_00169c58(int);
extern int two_hero_scene_update(void);

/* Laço curto de espera ativa: o pad de laços do projeto não conta o delay slot que o montador
   põe depois do jal. Deixando o delay slot explícito (só no EE), o laço sai com as 6 instruções
   do original. No port a macro some. */
#ifdef __mips__
#define JAL_DELAY_BEGIN() asm volatile(".set noreorder")
#define JAL_DELAY_END()   asm volatile("nop\n\t.set reorder")
#else
#define JAL_DELAY_BEGIN()
#define JAL_DELAY_END()
#endif

void FUN_001a5ff8(int wait)
{
    if (D_003F8054 == 0) {
        if (wait) {
            int busy;

            D_003F8054 = -1;
            do {
                JAL_DELAY_BEGIN();
                busy = two_hero_scene_update();
                JAL_DELAY_END();
            } while (busy);
            D_003F786C = 0;
            D_003F7E90 = 0;
            D_003FAC48 = 0;
        } else {
            FUN_00169c58(0);
            D_003F8054 = 1;
        }
    }
}
