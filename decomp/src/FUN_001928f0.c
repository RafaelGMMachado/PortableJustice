typedef int s32;
typedef struct Obj { char pad[0x10]; void *node; } Obj;
typedef struct Pt { s32 x, y; } Pt;
extern void FUN_00192390(void *, s32 *, s32 *);

s32 FUN_001928f0(Obj *self, Obj *other, s32 flags)
{
    struct { Pt a, b; } q;
    s32 dx, dy;

    if (flags == -1) {
        FUN_00192390(self->node, &q.a.x, &q.a.y);
        FUN_00192390(other->node, &q.b.x, &q.b.y);
        dx = q.b.x - q.a.x;
        dy = q.b.y - q.a.y;
        if (dx * dx + dy * dy == 0x240) {
            __asm__(""); /* impede o movz */
            return 0x18;
        }
        return 0x22;
    }
    {
        /* $3 fixo: o original testa o bit em v1 (forma C++ nao achada) */
#ifdef __mips__
        register s32 odd __asm__("$3") = flags & 1;
#else
        s32 odd = flags & 1;
#endif
        if (!odd) {
            __asm__(""); /* impede o movz */
            return 0x22;
        }
    }
    return 0x18;
}
