#include "../include/function_names.h"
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

extern void WMLeaderState_construct(Self *self);
extern void WMLeaderStateAttack_EyeBeamAttack_construct(A *a);
extern void WMLeaderStateAttack_TailFlickAttack_construct(B *b);
extern void WMLeaderStateAttack_TailSpinAttack_construct(B *b);
extern void WMLeaderStateAttack_TailWhipAttack_construct(B *b);
extern void WMLeaderStateAttack_SlashAttack_construct(B *b);
extern void WMLeaderStateAttack_LeapAttack_construct(B *b);

Self *WMLeaderStateAttack_construct(Self *self)
{
    WMLeaderState_construct(self);
    self->vtable = D_003C65E8;
    WMLeaderStateAttack_EyeBeamAttack_construct(&self->a);
    WMLeaderStateAttack_TailFlickAttack_construct(&self->b);
    WMLeaderStateAttack_TailSpinAttack_construct(&self->c);
    WMLeaderStateAttack_TailWhipAttack_construct(&self->d);
    WMLeaderStateAttack_SlashAttack_construct(&self->e);
    WMLeaderStateAttack_LeapAttack_construct(&self->f);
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
