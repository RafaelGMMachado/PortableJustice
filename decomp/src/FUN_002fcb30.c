#include "../include/function_names.h"
#ifdef __mips__
extern void lib_strcpy(char *);
#else /* o nome sobra em $a1 */
extern void lib_strcpy(char *, const char *);
#define FUN_003750c0(to) FUN_003750c0(to, v)
#endif
struct S { char pad0[8]; char c; };
void FUN_002fcb30(struct S *o, const char *v) { if (v) lib_strcpy((char *)o + 8); else o->c = 0; }
