typedef struct { char data[0x1C]; } A;   /* 0x008 */
typedef struct { char data[0x18]; } B;

typedef struct {
    int base;           /* 0x00 */
    void *vtable;       /* 0x04 */
    A a;                /* 0x08 */
    B b;                /* 0x24 */
    B c;                /* 0x3C */
    B d;                /* 0x54 */
    B e;                /* 0x6C */
    B f;                /* 0x84 */
    void *list[6];      /* 0x9C */
    int current;        /* 0xB4 */
    int mode;           /* 0xB8 */
} Self;

extern char D_003C65E8[];

extern void FUN_0039c6c8(Self *self);
extern void FUN_0039d410(A *a);
extern void FUN_0039d480(B *b);
extern void FUN_0039d4f0(B *b);
extern void FUN_0039d560(B *b);
extern void FUN_0030d980(B *b);
extern void FUN_0039d5d0(B *b);

Self *FUN_0030d430(Self *self)
{
    FUN_0039c6c8(self);
    self->vtable = D_003C65E8;
    FUN_0039d410(&self->a);
    FUN_0039d480(&self->b);
    FUN_0039d4f0(&self->c);
    FUN_0039d560(&self->d);
    FUN_0030d980(&self->e);
    FUN_0039d5d0(&self->f);
    self->current = -1;
    self->list[4] = &self->e;
    self->list[3] = &self->d;
    self->list[2] = &self->c;
    self->list[1] = &self->b;
    self->mode = 4;
    self->list[0] = &self->a;
    self->list[5] = &self->f;
    return self;
}
