/* O que muda entre a chamada de função do EE e a do PC, e as poucas instruções do processador que o jogo usa.
 *
 * EE_COUNT: contador de ciclos do processador (mfc0 $9). No PC, quem responde é port_cpu_count, da plataforma.
 * EE_SYNC: espera as escritas de memória terminarem; no PC não há o que esperar.
 * EE_SCRATCHPAD (só no PC): ponteiro para o endereço que o DMA do scratchpad recebe.
 *
 * Struct por valor como no EE também no PC. No console, um argumento struct com mais de 8 bytes chega como ponteiro, e
 * muita função do jogo é declarada com ponteiro onde a definição pede a struct. No i386 a struct iria inteira na pilha.
 * No PC, os dois lados passam a usar o ponteiro; no console nada muda.
 *   definição:  void f(BYREF_PARAM(V3, pos), int n) { BYREF_LOCAL(V3, pos) ... }
 *   declaração: void f(BYREF(V3), int);
 *   chamada:    f(BYREF_ARG(v), 1); */
#ifndef JLH_EE_ABI_H
#define JLH_EE_ABI_H

#ifdef __mips__
#define EE_COUNT(out) asm volatile("mfc0 %0,$9" : "=r"(out))
#define EE_SYNC() asm volatile("sync")
#define BYREF(type) type
#define BYREF_PARAM(type, name) type name
#define BYREF_LOCAL(type, name)
#define BYREF_ARG(...) __VA_ARGS__
#else
unsigned int port_cpu_count(void);
#define EE_COUNT(out) ((out) = port_cpu_count())
#define EE_SYNC() ((void)0)
#define EE_SCRATCHPAD(madr) ((char *)0x70000000 + ((madr) & 0x3FF0))
#define BYREF(type) type *
#define BYREF_PARAM(type, name) type *name##_ref
#define BYREF_LOCAL(type, name) type name = *name##_ref;
#define BYREF_ARG(...) ((__typeof__(__VA_ARGS__)[1]){__VA_ARGS__})
#endif

#endif /* JLH_EE_ABI_H */
