/* Despacho pelo tipo do heroi em campo (tabela D_006C2D60, registro de 0xB8 bytes). */
typedef struct Actor001d4a80 {
    char pad0[0x368];
    int hero;
} Actor001d4a80;

typedef struct Self001d4a80 {
    Actor001d4a80 *actor;
} Self001d4a80;

typedef struct Def001d4a80 {
    int kind;
    char pad4[0xB4];
} Def001d4a80;

extern Def001d4a80 D_006C2D60[];
extern void FUN_001331e8(Actor001d4a80 *actor);
extern void FUN_001334b0(Actor001d4a80 *actor);

void FUN_001d4a80(Self001d4a80 *self)
{
    switch (D_006C2D60[self->actor->hero].kind) {
    case 6:
        FUN_001331e8(self->actor);
        break;
    case 5:
    case 7:
    case 8:
        FUN_001334b0(self->actor);
        break;
    }
}
