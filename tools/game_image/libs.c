/* As rotinas da biblioteca que port/game/libc.cpp não define (lá, elas estão em outros arquivos do port). */
#include <string.h>
unsigned FUN_003751d8(const char *t) { return strlen(t); }
int FUN_00374f74(const char *a, const char *b) { int r = strcmp(a ? a : "", b ? b : ""); return (r > 0) - (r < 0); }
char *FUN_00374dd4(const char *t, int c) { return strchr(t, (char)c); }
void *FUN_00374a44(void *to, const void *from, unsigned n) { return memcpy(to, from, n); }
