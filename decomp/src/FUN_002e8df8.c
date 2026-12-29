/* FUN_002e8df8: entra no estado 8 (guarda o anterior), toca a animacao e reinicia os contadores. Nomes sao hipoteses. */
typedef int s32; typedef float f32;

typedef struct Boss {
    char pad0[0x48C];
    s32 f48C;
    char pad490[4];
    s32 f494;
    char pad498[0x14];
    s32 state;      /* 0x4AC */
    s32 prevState;  /* 0x4B0 */
    char pad4B4[8];
    s32 f4BC;
    char pad4C0[8];
    s32 f4C8;
    char pad4CC[0xC];
    s32 f4D8;
    s32 f4DC;
    s32 f4E0;
} Boss;

extern void FUN_002cae10(Boss *, char *);
extern void FUN_002cbd38(Boss *, f32, f32);
extern char D_003E83C8[];
extern const f32 D_003FBCC4; /* const: sem ele a carga sobe para antes dos stores */

void FUN_002e8df8(Boss *self) {
    self->f4BC = 0;
    self->prevState = self->state;
    self->state = 8;
    FUN_002cae10(self, D_003E83C8);
    self->f48C = 0;
    self->f4DC = 0;
    self->f4C8 = 0;
    self->f494 = 1;
    self->f4D8 = 255;
    self->f4E0 = 30;
    FUN_002cbd38(self, D_003FBCC4, 3.0f);
}
