#include "../include/function_names.h"
extern void debug_print(int, char *, void *);
extern void heap_free(void *);
extern char D_003EBAA8[];
void FUN_00319d00(void *o) { debug_print(0x20, D_003EBAA8, o); heap_free(o); }
