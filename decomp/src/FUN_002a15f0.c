#include "../include/function_names.h"
asm(".extern D_003F98E0, 4");
#include "../include/common.h"

struct H { char p[12]; char *w; };
typedef struct H H;
typedef struct Ent { char p[0x40]; u64 flags; } Ent;
typedef struct Cnt { s32 n; } Cnt;

void handle_set(H **a0, char *a1);
void *handle_target(void *a0);
void FUN_001822a0(void *a0);
void FUN_002a1510(void);

extern Cnt D_003F98E0;
extern H *D_006CA758[];

static inline s32 slot(void *h) { return (u8)(((Ent *)handle_target(h))->flags >> 50) & 0x3F; }

void FUN_002a15f0(void)
{
    s32 i;
    H **h;

    i = 0;
    if (D_003F98E0.n > 0) {
        do {
            for (;;) {
                h = &D_006CA758[i];
                if (slot(h) == i)
                    break;
                {
                    s32 j = slot(h);
                    char *t = handle_target(h);
                    H **g = &D_006CA758[j];
                    handle_set(h, handle_target(g));
                    handle_set(g, t);
                }
            }
            i++;
        } while (i < D_003F98E0.n);
    }
    FUN_001822a0(FUN_002a1510);
}
