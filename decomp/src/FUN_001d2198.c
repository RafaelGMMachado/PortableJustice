typedef struct {
    char pad_000[0x368];
    int def;
} Ent;

typedef struct {
    Ent *ent;
} Self;

typedef struct {
    int type;
    char pad_004[0xB8 - 4];
} Def;

extern Def D_006C2D60[];

extern void FUN_0012f750(Ent *ent);
extern void FUN_00130388(Ent *ent);
extern void FUN_00131028(Ent *ent);
extern void FUN_00131620(Ent *ent);
extern void FUN_00131df0(Ent *ent);
extern void FUN_00132420(Ent *ent);
extern void FUN_00132830(Ent *ent);
extern void FUN_00132b50(Ent *ent);

void FUN_001d2198(Self *self)
{
    switch (D_006C2D60[self->ent->def].type) {
    case 4:
        FUN_0012f750(self->ent);
        break;
    case 3:
        FUN_00130388(self->ent);
        break;
    case 6:
        FUN_00131028(self->ent);
        break;
    case 1:
        FUN_00131620(self->ent);
        break;
    case 2:
        FUN_00131df0(self->ent);
        break;
    case 5:
    case 7:
    case 8:
        FUN_00132420(self->ent);
        break;
    case 10:
        FUN_00132830(self->ent);
        break;
    default:
        FUN_00132b50(self->ent);
        break;
    }
}
