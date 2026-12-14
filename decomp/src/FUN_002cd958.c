/* Despacho por estado (campo +0x504) para os tratadores de cada estado. */
typedef struct Self002cd958 {
    char pad0[0x504];
    unsigned int state;
} Self002cd958;

extern void FUN_002cdb68(Self002cd958 *self, int a);
extern void FUN_002cdc58(Self002cd958 *self, int a);
extern void FUN_002ce260(Self002cd958 *self);
extern void FUN_002cee30(Self002cd958 *self);
extern void FUN_002cf698(Self002cd958 *self);
extern void FUN_002d0230(Self002cd958 *self);
extern void FUN_002d0de0(Self002cd958 *self, int a);
extern void FUN_002d11e0(Self002cd958 *self);

void FUN_002cd958(Self002cd958 *self)
{
    switch (self->state) {
    case 0:
        FUN_002cdb68(self, 0);
        break;
    case 1:
        FUN_002cdc58(self, 0);
        break;
    case 7:
        FUN_002d0de0(self, 0);
        break;
    case 8:
        FUN_002d11e0(self);
        break;
    case 3:
        FUN_002ce260(self);
        break;
    case 4:
        FUN_002cee30(self);
        break;
    case 5:
        FUN_002cf698(self);
        break;
    case 6:
        FUN_002d0230(self);
        break;
    case 2:
        break;
    }
}
