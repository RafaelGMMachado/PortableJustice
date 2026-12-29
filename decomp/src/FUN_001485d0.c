/* Wide-string copy. */
void FUN_001485d0(unsigned short *d, unsigned short *s)
{
#ifndef __mips__
    if (!s)
        s = (unsigned short *)L""; /* texto sem tradução: no console, o endereço 0 é legível e vale vazio */
#endif
    while (*s) {
        *d = *s;
        s++;
        d++;
    }
    *d = 0;
}
