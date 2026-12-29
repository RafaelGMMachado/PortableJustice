typedef unsigned short u16;
typedef int s32;
typedef int u64m __attribute__((mode(DI)));

typedef struct Entry { u64m set; u64m clear; } Entry;
typedef struct Tab { Entry v[64]; } Tab;
typedef struct Self { char pad0[0x40]; u64m mask; u16 flags; char pad4A[0x5A - 0x4A]; u16 first; } Self;

u64m FUN_0017d9b0(Self *self, s32 bits)
{
    u64m r = ~self->mask;
    s32 i;
    Entry *p;

    if ((self->flags & 2) && bits != 0) {
        self = (Self *)((Entry *)self + self->first);
#ifdef __mips__
        asm("" : "=r"(p) : "0"(self));
#else
        p = (Entry *)self;
#endif
        for (i = 0; bits != 0; i++) {
            if (bits & 1) {
                u64m c;
                r |= p->set;
                c = ((Tab *)self)->v[i].clear;
                r = r & ~c;
            }
            p++;
            bits >>= 1;
        }
    }
    return r;
}
