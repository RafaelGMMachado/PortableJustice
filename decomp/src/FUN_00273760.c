typedef int s32;
typedef unsigned int u32;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct Self {
    char pad0[0x58];
    union {
        u64 flags;
        struct { s32 pad; s32 seq[15]; } s;
    } u;
} Self;

extern u32 FUN_00188c60(Self *);

/* Sorteia a sequencia (4 valores a partir de 0x7B), sem repetir o anterior. */
void FUN_00273760(Self *self)
{
    u32 i;

    for (i = 0; i < ((u32)(self->u.flags >> 2) & 0xF); i++) {
        self->u.s.seq[i] = (FUN_00188c60(self) & 3) + 0x7B;
        if (i != 0 && self->u.s.seq[i] == self->u.s.seq[i - 1]) {
            self->u.s.seq[i] = (FUN_00188c60(self) & 3) + 0x7B;
        }
    }
}
