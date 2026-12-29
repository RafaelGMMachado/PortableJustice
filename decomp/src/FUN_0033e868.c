typedef unsigned short u16;
struct Obj {
    char pad0[0x60];
    unsigned char b60;
    char pad61[0x94 - 0x61];
    void *p94;
    void *p98;
    void *p9c;
    u16 *text;
};

extern int FUN_00148758(u16 *);
extern u16 *FUN_001485d0(u16 *, u16 *);
extern u16 *FUN_00148788(u16 *, int);
extern void *FUN_0017c7a0(int);
extern void FUN_0017c808(void *);

void FUN_0033e868(struct Obj *o, u16 *str, int keep)
{
    int len;
    u16 *p;

    o->b60 = 0;
    if (!str || !*str) {
        if (o->text) {
            FUN_0017c808(o->text);
            o->text = 0;
        }
    } else if (!keep) {
        len = FUN_00148758(str);
        if (!o->text || FUN_00148758(o->text) < len) {
            if (o->text)
                FUN_0017c808(o->text);
            o->text = FUN_0017c7a0((len + 1) * 2);
            /* mantém len vivo até aqui: sem isto str e len trocam de registrador (s1/s2) */
            asm("" : : "r"(len));
        }
        FUN_001485d0(o->text, str);
        for (p = FUN_00148788(o->text, 0xD); p; p = FUN_00148788(p + 1, 0xD))
            *p = 0xA;
        if (o->p94) {
            FUN_0017c808(o->p94);
            o->p94 = 0;
        }
        if (o->p98) {
            FUN_0017c808(o->p98);
            o->p98 = 0;
        }
    }
}
