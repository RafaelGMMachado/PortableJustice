void FUN_001486b0(unsigned short *d, unsigned short *s)
{
#ifndef __mips__
    if (!s)
        s = (unsigned short *)L""; /* texto sem tradução, como em FUN_001485d0 */
#endif
    while (*d)
        d++;
    while (*s)
        *d++ = *s++;
    *d = 0;
}
