/* func_0015E7C8: escreve na tela o relatorio das categorias de recursos (tempos e memoria em KB).
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 f0; u32 count; } List;
typedef struct { char name[0x20]; f32 total; f32 used; s32 mem; s32 mem2; } Cat;
typedef struct { char pad0[0x5C]; List cats; } Self;

extern s32 D_003F7588;
extern char D_003CD7C8[], D_003CD7E8[], D_003CD820[], D_003CD858[], D_003CD888[], D_003CD8B0[];

extern void text_batch_begin(s32, s32, u32, s32);
extern s32 lib_sprintf(char *, const char *, ...);
extern void text_draw_ascii(s32, s32, char *, s32);
extern Cat *FUN_00385300(List *, u32);
extern void text_batch_end(void);

void GadsManagerImpl_v36(Self *self, s32 x, s32 y)
{
    char buf[0x80];
    List *cats = &self->cats;
    s32 total, mem2, mem, used, line;
    u32 i;

#ifdef __mips__
    /* so para casar: o original copia y duas vezes (duas instrucoes move reais); o efeito e line = y */
    { s32 t; __asm__("move %0,%1" : "=r"(t) : "r"(y)); __asm__("move %0,%1" : "=r"(line) : "r"(t)); }
#else
    line = y;
#endif
    text_batch_begin(D_003F7588, 7, 0x7F7F7F7F, -1);
    mem = 0; mem2 = 0; used = 0; i = 0; total = 0;
    lib_sprintf(buf, D_003CD7C8);
    text_draw_ascii(x, line, buf, 100000);
    line += 18;
    lib_sprintf(buf, D_003CD7E8);
    text_draw_ascii(x, line, buf, 100000);
    line += 18;
    lib_sprintf(buf, D_003CD820);
    text_draw_ascii(x, line, buf, 100000);
    line += 18;
    for (; i < cats->count; i++) {
        Cat *c = FUN_00385300(cats, i);
        lib_sprintf(buf, D_003CD858, c, (s32)(c->total - c->used), c->mem / 1024, c->mem2 / 1024);
        text_draw_ascii(x, line, buf, 100000);
        line += 18;
        total += (s32)c->total;
        used += (s32)c->used;
        mem += c->mem;
        mem2 += c->mem2;
    }
    lib_sprintf(buf, D_003CD888);
    text_draw_ascii(x, line, buf, 100000);
    line += 18;
    lib_sprintf(buf, D_003CD8B0, total - used, used, total, mem / 1024, mem2 / 1024);
    text_draw_ascii(x, line, buf, 100000);
    text_batch_end();
}
