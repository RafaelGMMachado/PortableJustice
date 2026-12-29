typedef int s32;

typedef struct Obj {
    char pad00[0xC];
    s32 fC;                 /* 0x0C */
} Obj;

/* O original grava em +0xC o que estiver em v0, sem defini-lo (variável não iniciada), e deixa um nop
   antes do retorno. Fora do EE o valor é indefinido; aqui fica 0. */
void func_00384098(Obj *self)
{
    s32 v;

#ifndef __mips__
    v = 0;
#endif
    self->fC = v;
#ifdef __mips__
    __asm__("nop");
#endif
}
