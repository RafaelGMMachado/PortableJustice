typedef int s64 __attribute__((mode(DI)));

typedef struct {
    char pad0[0x50];
    s64 f50;
    s64 f58;
} Obj0032aea8;

void FUN_0032aea8(Obj0032aea8 *self)
{
    self->f50 = 0;
    self->f58 = 0;
}
