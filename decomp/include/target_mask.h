/*
 * Marca de alvos (flags de ator, 64 bits). O código casado declara `int`, que no console chega num
 * registrador de 64 bits; no PC o `int` cortaria as marcas de cima (só inimigos virava "todos").
 * __typeof__ em vez de `long long` porque há arquivo com `#define long long long`.
 */
#ifndef JLH_TARGET_MASK_H
#define JLH_TARGET_MASK_H
#ifdef __mips__
typedef int TargetMask;
#else
typedef __typeof__(0LL) TargetMask;
#endif
#endif
