/* Troca a thread que descomprime texturas: carrega o scratchpad com o que ela guardou, acorda a thread e, na
   volta, guarda o scratchpad de novo; mede o tempo gasto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct FSprite {
    char p0[0x1C];
    s32 frame;      /* 0x1C: quadro do ultimo uso */
} FSprite;

asm(".extern D_003F8468, 4");
asm(".extern D_003FB110, 4");
extern s32 D_003F8468, D_003FB110, D_003F7370;
extern FSprite *volatile D_003FB120;
extern char D_006B8000[0x4000];
extern s32 WakeupThread(s32);

#define REG(a) (*(volatile s32 *)(__PTRDIFF_TYPE__)(a))

static inline void to_spr(s32 spr, void *mem, s32 size)
{
#ifdef __mips__
    REG(0x1000E010) = 0x200;
    REG(0x1000D410) = (s32)(__PTRDIFF_TYPE__)mem;
    REG(0x1000D480) = spr;
    REG(0x1000D420) = (size + 0xF) >> 4;
    asm volatile("sync");
    REG(0x1000D400) = 0x100;
    asm volatile("sync");
    if (!(REG(0x1000E010) & 0x200)) {
        do {
        } while (!(REG(0x1000E010) & 0x200));
    }
    asm volatile("sync.p");
#else
    __builtin_memcpy((void *)(__PTRDIFF_TYPE__)spr, mem, (size + 0xF) >> 4 << 4);
#endif
}

static inline void from_spr(s32 spr, void *mem, s32 size)
{
#ifdef __mips__
    REG(0x1000E010) = 0x100;
    REG(0x1000D010) = (s32)(__PTRDIFF_TYPE__)mem;
    REG(0x1000D080) = spr;
    REG(0x1000D020) = (size + 0xF) >> 4;
    asm volatile("sync");
    REG(0x1000D000) = 0x100;
    asm volatile("sync");
    if (!(REG(0x1000E010) & 0x100)) {
        do {
        } while (!(REG(0x1000E010) & 0x100));
    }
    asm volatile("sync.p");
#else
    __builtin_memcpy(mem, (void *)(__PTRDIFF_TYPE__)spr, (size + 0xF) >> 4 << 4);
#endif
}

void texture_thread_switch(void)
{
    s32 start = REG(0x10000000);

    if (D_003FB120)
        D_003FB120->frame = D_003F7370;
    to_spr(0x70000000, D_006B8000, 0x4000);
    WakeupThread(D_003FB110);
    from_spr(0x70000000, D_006B8000, 0x4000);
    D_003F8468 = REG(0x10000000) - start;
}
