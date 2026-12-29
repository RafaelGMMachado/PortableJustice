/* FUN_002f4950 (boss::DummyObj): avanca o passo e escolhe as contagens de cada fase. Nomes sao hipoteses. */
typedef int s32;

typedef struct Obj {
    char p0[0x488];
    s32 x488;
    s32 x48C;
    s32 x490;
    char p494[0xC];
    s32 phase;          /* 0x4A0 */
    s32 step;           /* 0x4A4 */
    char p4A8[0x34];
    s32 a;              /* 0x4DC */
    s32 b;              /* 0x4E0 */
    s32 noA;            /* 0x4E4 */
    s32 noB;            /* 0x4E8 */
} Obj;

void FUN_002f4950(Obj *self)
{
    self->x488 = 4;
    self->x490 = 0;
    self->a = 0;
    self->b = 0;
    self->step++;
    switch (self->phase) {
    case 1:
        self->a = 10;
        break;
    case 2:
        self->a = 25;
        break;
    case 3:
        switch (self->step) {
        case 1:
            self->b = 3;
            self->a = 10;
            break;
        case 2:
            self->b = 6;
            break;
        case 3:
            self->b = 6;
            break;
        }
        break;
    }
    self->noA = self->a == 0;
    self->noB = self->b == 0;
}
