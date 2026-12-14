/* Destrutor do g++ 2.95 (hipótese): destrói os 32 elementos de +0x80 de trás para frente e, com o bit 0 de
 * flags, libera o objeto. Irmã da FUN_00386c58. */
typedef short s16;
typedef int s32;

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *self, s32 flags); } VEnt;
typedef struct Elem { const VEnt *vtbl; char p4[0x100]; } Elem;
typedef struct Obj { char p0[0x80]; Elem elem[32]; } Obj;

extern void FUN_0017c7e8(void *p);

void FUN_0019d830(Obj *self, s32 flags)
{
    Elem *p;

    if (self->elem != 0) {
        for (p = self->elem + 32; self->elem != p;) {
            p--;
            p->vtbl[8].fn((char *)p + p->vtbl[8].delta, 0);
        }
    }
    if (flags & 1) {
        FUN_0017c7e8(self);
    }
}
