typedef signed char s8; typedef unsigned char u8;

/* Pula quebras de linha e copia ate a proxima; devolve onde parou. */
char *FUN_001a4b10(char *s, char *d) {
    while (*s != 0 && (*s == 10 || *s == 13)) s++;
    while (*s != 0 && *s != 10 && *s != 13) { *d = *s; s++; d++; }
    *d = 0;
    return s;
}
