#include "../include/function_names.h"
struct O { char p[0x180]; int v; };
#ifdef __mips__
extern void lib_strcpy(char *);

void StandardPlayerBot_v11(struct O *o)
#else /* o nome sobra em $a1 */
extern void lib_strcpy(char *, const char *);
#define FUN_003750c0(to) FUN_003750c0(to, name)

void StandardPlayerBot_v11(struct O *o, const char *name)
#endif
{
    o->v = 3;
    lib_strcpy((char *)o + 0x184);
}
