/* A VU0 vista pelo C fora do EE: cada função faz o que uma instrução do coprocessador faz. Quem as fornece é o port (port/app/vu0.cpp). */
#ifndef EE_VU0_H
#define EE_VU0_H
#ifndef __mips__

extern void vu0_load(int reg, const void *from);   /* lqc2 */
extern void vu0_store(int reg, void *to);          /* sqc2 */
extern void vu0_start(int address);                /* vcallms: roda até o fim */
extern void vu0_first(const void *p, const void *q);
extern void vu0_load3(const void *p, const void *q, int a, int b, int c);
extern void vu0_store3(void *p, void *q, int a, int b, int c);

#endif
#endif
